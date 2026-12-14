#include <functional>
#include <iostream>
#include <memory>
#include <print>
#include <ranges>
#include <unordered_map>
#include <unordered_set>

#include "utils.h"

using Pos = Point<int>;
using LocationMap = std::unordered_map<std::string, Pos>;

class Recipe
{
 public:
  virtual ~Recipe() = default;
  virtual std::optional<Pos> DeterminePosition(
      const LocationMap &location_map) const = 0;
  virtual std::generator<std::string> MissingDependencies(
      const LocationMap &location_map) const = 0;
};

using RecipeMap =
    std::unordered_map<std::string, std::vector<std::shared_ptr<Recipe>>>;

class OffsetRecipe : public Recipe
{
 public:
  OffsetRecipe(std::string target_id, std::string origin_id, int dx, int dy)
      : target_id(target_id), origin_id(origin_id), offset{dx, dy}
  {
  }

  std::optional<Pos> DeterminePosition(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(origin_id))
      return std::nullopt;

    auto origin_pos = location_map.at(origin_id);
    return Pos{origin_pos.x + offset.x, origin_pos.y + offset.y};
  }

  std::generator<std::string> MissingDependencies(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(origin_id))
      co_yield origin_id;
  }

  std::string origin_id, target_id;
  Pos offset;
};

class BetweenRecipe : public Recipe
{
 public:
  BetweenRecipe(
      std::string left_id, std::string middle_id, std::string right_id)
      : left_id(left_id), middle_id(middle_id), right_id(right_id)
  {
  }

  std::optional<Pos> DeterminePosition(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(left_id) || !location_map.contains(right_id))
      return std::nullopt;

    auto left_pos = location_map.at(left_id);
    auto right_pos = location_map.at(right_id);
    return Pos{(left_pos.x + right_pos.x) / 2, (left_pos.y + right_pos.y) / 2};
  }

  std::generator<std::string> MissingDependencies(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(left_id))
      co_yield left_id;

    if (!location_map.contains(right_id))
      co_yield right_id;
  }

  std::string left_id, middle_id, right_id;
};

class ToTheLeftRecipe : public BetweenRecipe
{
 public:
  ToTheLeftRecipe(
      std::string left_id, std::string middle_id, std::string right_id)
      : BetweenRecipe(left_id, middle_id, right_id)
  {
  }

  std::optional<Pos> DeterminePosition(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(middle_id) || !location_map.contains(right_id))
      return std::nullopt;

    auto middle_pos = location_map.at(middle_id);
    auto right_pos = location_map.at(right_id);
    Pos towards_left = {middle_pos.x - right_pos.x, middle_pos.y - right_pos.y};
    return Pos{middle_pos.x + towards_left.x, middle_pos.y + towards_left.y};
  }

  std::generator<std::string> MissingDependencies(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(middle_id))
      co_yield middle_id;

    if (!location_map.contains(right_id))
      co_yield right_id;
  }
};

class ToTheRightRecipe : public BetweenRecipe
{
 public:
  ToTheRightRecipe(
      std::string left_id, std::string middle_id, std::string right_id)
      : BetweenRecipe(left_id, middle_id, right_id)
  {
  }

  std::optional<Pos> DeterminePosition(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(left_id) || !location_map.contains(middle_id))
      return std::nullopt;

    auto left_pos = location_map.at(left_id);
    auto middle_pos = location_map.at(middle_id);
    Pos towards_right = {middle_pos.x - left_pos.x, middle_pos.y - left_pos.y};
    return Pos{middle_pos.x + towards_right.x, middle_pos.y + towards_right.y};
  }

  std::generator<std::string> MissingDependencies(
      const LocationMap &location_map) const override
  {
    if (!location_map.contains(left_id))
      co_yield left_id;

    if (!location_map.contains(middle_id))
      co_yield middle_id;
  }
};

Pos ParseDiffPosition(std::string_view diff_str)
{
  auto comma_idx = diff_str.find(',');
  auto dx_str = std::string(diff_str.begin(), diff_str.begin() + comma_idx);
  auto dy_str = std::string(diff_str.begin() + comma_idx + 1, diff_str.end());
  auto dx_mul = dx_str.at(0) == '+' ? 1 : -1,
       dy_mul = dy_str.at(0) == '+' ? 1 : -1;
  dx_str.erase(0, 1);
  dy_str.erase(0, 1);
  return Pos{std::stoi(dx_str) * dx_mul, std::stoi(dy_str) * dy_mul};
}

LocationMap location_map;
RecipeMap recipe_map;

std::optional<Pos> FindPos(
    std::string id,
    std::unordered_set<std::shared_ptr<Recipe>> awaiting_recipes = {})
{
  std::print("\r{} found  ", location_map.size());

  if (location_map.contains(id))
    return location_map.at(id);

  if (!recipe_map.contains(id))
    return std::nullopt;

  for (const auto &recipe : recipe_map.at(id))
  {
    auto maybe_pos = recipe->DeterminePosition(location_map);

    if (maybe_pos.has_value())
    {
      location_map.emplace(id, maybe_pos.value());
      return maybe_pos;
    }

    if (awaiting_recipes.contains(recipe))
    {
      continue;
    }

    for (const auto &dep : recipe->MissingDependencies(location_map))
    {
      awaiting_recipes.insert(recipe);
      FindPos(dep, awaiting_recipes);  // return value ignored
      awaiting_recipes.erase(recipe);
    }

    // retry after hopefully satisfying dependencies
    maybe_pos = recipe->DeterminePosition(location_map);

    if (maybe_pos.has_value())
    {
      location_map.emplace(id, maybe_pos.value());
      return maybe_pos;
    }
  }

  return std::nullopt;
}

int main(int argc, char *argv[])
{
  std::string line;

  while (!std::cin.eof())
  {
    std::getline(std::cin, line);

    if (line.empty())
      break;

    const auto &tokens =
        Tokenize(line, ' ') | std::ranges::to<std::vector<std::string>>();
    std::string target_id = tokens.at(0);

    if (line.find("between") != std::string::npos)
    {
      auto left_id = tokens.at(3);
      auto right_id = tokens.at(5);

      if (!recipe_map.contains(target_id))
        recipe_map.emplace(target_id, std::vector<std::shared_ptr<Recipe>>{});

      recipe_map.at(target_id).emplace_back(
          std::make_shared<BetweenRecipe>(left_id, target_id, right_id));

      if (!recipe_map.contains(left_id))
        recipe_map.emplace(left_id, std::vector<std::shared_ptr<Recipe>>{});

      recipe_map.at(left_id).emplace_back(
          std::make_shared<ToTheLeftRecipe>(left_id, target_id, right_id));

      if (!recipe_map.contains(right_id))
        recipe_map.emplace(right_id, std::vector<std::shared_ptr<Recipe>>{});

      recipe_map.at(right_id).emplace_back(
          std::make_shared<ToTheRightRecipe>(left_id, target_id, right_id));
    }
    else if (line.find("from") != std::string::npos)
    {
      auto origin_id = tokens.at(4);
      auto diff = ParseDiffPosition(tokens.at(2));

      if (!recipe_map.contains(target_id))
        recipe_map.emplace(target_id, std::vector<std::shared_ptr<Recipe>>{});

      // A is +x,-y from B
      recipe_map.at(target_id).emplace_back(
          std::make_shared<OffsetRecipe>(target_id, origin_id, diff.x, diff.y));

      if (!recipe_map.contains(origin_id))
        recipe_map.emplace(origin_id, std::vector<std::shared_ptr<Recipe>>{});

      // B is -x,+y from A
      recipe_map.at(origin_id).emplace_back(
          std::make_shared<OffsetRecipe>(
              origin_id, target_id, -diff.x, -diff.y));
    }
    else  // concrete position provided
    {
      auto position_str = tokens.at(3);
      auto comma_idx = position_str.find(',');
      location_map.emplace(
          target_id,
          Pos{std::stoi(
                  std::string(
                      position_str.begin(), position_str.begin() + comma_idx)),
              std::stoi(
                  std::string(
                      position_str.begin() + comma_idx + 1,
                      position_str.end()))});
    }
  }

  std::println("{} locations total", recipe_map.size());

  auto maybe_pos = FindPos(argc > 1 ? argv[1] : "X");

  if (maybe_pos.has_value())
    std::println("\n{}", maybe_pos.value());
  else
    std::println("\nNo solution.");
}
