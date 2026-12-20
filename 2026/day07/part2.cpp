#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <memory>
#include <print>
#include <queue>
#include <ranges>
#include <unordered_map>
#include <unordered_set>

#include "part2_utils.h"
#include "utils.h"

LabelToPosMap label_to_pos_map;
RepMap rep_map;

class OffsetRecipe : public Recipe
{
 public:
  OffsetRecipe(std::string target_id, std::string origin_id, int dx, int dy)
      : target_id(target_id), origin_id(origin_id), offset{dx, dy}
  {
  }

  std::optional<Pos> DeterminePosition(
      const LabelToPosMap &label_to_pos_map) const override
  {
    if (!label_to_pos_map.contains(dsds::Find(rep_map, origin_id)))
      return std::nullopt;

    auto origin_pos = label_to_pos_map.at(dsds::Find(rep_map, origin_id));
    return Pos{origin_pos.x + offset.x, origin_pos.y + offset.y};
  }

  std::generator<std::string> Dependencies() const override
  {
    co_yield dsds::Find(rep_map, origin_id);
  }

  std::generator<std::string> Inferred() const override
  {
    co_yield dsds::Find(rep_map, target_id);
  }

  const std::string origin_id, target_id;
  const Pos offset;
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
      const LabelToPosMap &label_to_pos_map) const override
  {
    if (!label_to_pos_map.contains(dsds::Find(rep_map, left_id)) ||
        !label_to_pos_map.contains(dsds::Find(rep_map, right_id)))
      return std::nullopt;

    auto left_pos = label_to_pos_map.at(dsds::Find(rep_map, left_id));
    auto right_pos = label_to_pos_map.at(dsds::Find(rep_map, right_id));
    return Pos{(left_pos.x + right_pos.x) / 2, (left_pos.y + right_pos.y) / 2};
  }

  std::generator<std::string> Dependencies() const override
  {
    co_yield dsds::Find(rep_map, left_id);
    co_yield dsds::Find(rep_map, right_id);
  }

  std::generator<std::string> Inferred() const override
  {
    co_yield dsds::Find(rep_map, middle_id);
  }

  const std::string left_id, middle_id, right_id;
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
      const LabelToPosMap &label_to_pos_map) const override
  {
    if (!label_to_pos_map.contains(dsds::Find(rep_map, middle_id)) ||
        !label_to_pos_map.contains(dsds::Find(rep_map, right_id)))
      return std::nullopt;

    auto middle_pos = label_to_pos_map.at(dsds::Find(rep_map, middle_id));
    auto right_pos = label_to_pos_map.at(dsds::Find(rep_map, right_id));
    Pos towards_left = {middle_pos.x - right_pos.x, middle_pos.y - right_pos.y};
    return Pos{middle_pos.x + towards_left.x, middle_pos.y + towards_left.y};
  }

  std::generator<std::string> Dependencies() const override
  {
    co_yield dsds::Find(rep_map, middle_id);
    co_yield dsds::Find(rep_map, right_id);
  }

  std::generator<std::string> Inferred() const override
  {
    co_yield dsds::Find(rep_map, left_id);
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
      const LabelToPosMap &label_to_pos_map) const override
  {
    if (!label_to_pos_map.contains(dsds::Find(rep_map, left_id)) ||
        !label_to_pos_map.contains(dsds::Find(rep_map, middle_id)))
      return std::nullopt;

    auto left_pos = label_to_pos_map.at(dsds::Find(rep_map, left_id));
    auto middle_pos = label_to_pos_map.at(dsds::Find(rep_map, middle_id));
    Pos towards_right = {middle_pos.x - left_pos.x, middle_pos.y - left_pos.y};
    return Pos{middle_pos.x + towards_right.x, middle_pos.y + towards_right.y};
  }

  std::generator<std::string> Dependencies() const override
  {
    co_yield dsds::Find(rep_map, left_id);
    co_yield dsds::Find(rep_map, middle_id);
  }

  std::generator<std::string> Inferred() const override
  {
    co_yield dsds::Find(rep_map, right_id);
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

// std::optional<Pos> FollowBetweenChain(
//     std::string origin, std::string target, std::string right, int div = 2)
// {
//   if (label_to_pos_map.contains(target))
//     return label_to_pos_map.at(target);

//   if (label_to_pos_map.contains(origin) && label_to_pos_map.contains(right))
//   {
//     auto right_pos = label_to_pos_map.at(right);
//     Pos from_right_to_target{
//         label_to_pos_map.at(origin).x - right_pos.x,
//         label_to_pos_map.at(origin).y - right_pos.y};
//     Pos target_pos{
//         right_pos.x + from_right_to_target.x / div,
//         right_pos.y + from_right_to_target.y / div};
//     label_to_pos_map.emplace(target, target_pos);
//     return std::make_optional<Pos>(target_pos);
//   }

//   for (const auto &recipe : recipe_map.at(target))
//   {
//     auto recipe_cast = dynamic_cast<ToTheLeftRecipe *>(recipe.get());

//     if (recipe_cast == nullptr)
//       continue;

//     if (recipe_cast->left_id != target || recipe_cast->middle_id != right)
//       continue;

//     auto right_pos = FollowBetweenChain(
//         origin, recipe_cast->middle_id, recipe_cast->right_id, div + 2);

//     if (!right_pos.has_value())
//       continue;

//     Pos from_right_to_target{
//         label_to_pos_map.at(origin).x - right_pos.value().x,
//         label_to_pos_map.at(origin).y - right_pos.value().y};
//     Pos target_pos{
//         right_pos.value().x + from_right_to_target.x / div,
//         right_pos.value().y + from_right_to_target.y / div};
//     label_to_pos_map.emplace(target, target_pos);
//     return std::make_optional<Pos>(target_pos);
//   }

//   return std::nullopt;
// }

std::optional<Pos> FindPositionOfLabel(std::string id)
{
  std::unordered_set<std::string> undetermined_ids =
      std::views::keys(label_to_pos_map) |
      std::views::filter(
          [](const auto &id)
          {
            return !label_to_pos_map.contains(id);
          }) |
      std::ranges::to<std::unordered_set>();
  bool progress = true;

  while (!label_to_pos_map.contains(id) && progress)
  {
    std::print("\r{} found  ", label_to_pos_map.size());
    progress = false;

    std::unordered_set<std::string> determined_this_loop{};

    for (const auto undetermined_id : undetermined_ids)
    {
      auto recipes = rep_map.at(dsds::Find(rep_map, undetermined_id)).recipes;

      for (const auto &recipe : recipes)
      {
        auto maybe_pos = recipe->DeterminePosition(label_to_pos_map);

        if (maybe_pos.has_value())
        {
          progress = true;
          label_to_pos_map.emplace(undetermined_id, maybe_pos.value());
          determined_this_loop.emplace(undetermined_id);

          break;
        }

        // auto between = dynamic_cast<BetweenRecipe *>(recipe.get());

        // if (between == nullptr ||
        // !label_to_pos_map.contains(between->left_id))
        //   continue;

        // maybe_pos = FollowBetweenChain(
        //     between->left_id, undetermined_id, between->right_id);

        // if (maybe_pos.has_value())
        // {
        //   progress = true;
        //   label_to_pos_map.emplace(undetermined_id, maybe_pos.value());
        //   determined_this_loop.emplace(undetermined_id);

        //   break;
        // }
      }
    }

    for (const auto &determined : determined_this_loop)
      undetermined_ids.erase(determined);
  }

  return label_to_pos_map.contains(id)
             ? std::optional<Pos>(label_to_pos_map.at(id))
             : std::nullopt;
}

// void PrintTransitiveBetweens()
// {
//   std::println("Connected \"between\" instructions:");

//   for (const auto &r_vec1 : std::views::values(recipe_map))
//   {
//     for (const auto &r1 : r_vec1)
//     {
//       auto cast_r1 = dynamic_cast<BetweenRecipe *>(r1.get());

//       if (cast_r1 == nullptr)
//         continue;

//       for (const auto &r_vec2 : std::views::values(recipe_map))
//       {
//         for (const auto &r2 : r_vec2)
//         {
//           auto cast_r2 = dynamic_cast<BetweenRecipe *>(r1.get());

//           if (cast_r2 == nullptr)
//             continue;

//           if (cast_r1->middle_id == cast_r2->left_id &&
//               cast_r1->right_id == cast_r2->middle_id)
//           {
//             std::println("found");
//           }
//         }
//       }
//     }
//   }

//   std::println("");
// }

// void SearchIdenticalLabels(std::string origin)
// {
//   std::queue<std::string> to_consider_queue({origin});
//   std::unordered_map<std::string, bool> visited;

//   while (!to_consider_queue.empty())
//   {
//     auto current = dsds::Find(rep_map, to_consider_queue.front());
//     to_consider_queue.pop();

//     if (visited.contains(current))
//       continue;

//     visited[current] = true;

//     for (const auto current_recipe :
//          rep_map.at(dsds::Find(rep_map, current)).second.second)
//     {
//       auto offset_recipe = dynamic_cast<OffsetRecipe
//       *>(current_recipe.get());

//       if (offset_recipe != nullptr)
//       {
//         for (const auto origin_recipe :
//              rep_map.at(dsds::Find(rep_map, offset_recipe->origin_id))
//                  .second.second)
//         {
//           auto origin_offset_recipe =
//               dynamic_cast<OffsetRecipe *>(origin_recipe.get());

//           if (origin_offset_recipe == nullptr ||
//               origin_offset_recipe->target_id == current)
//             continue;

//           if (origin_offset_recipe->offset == -offset_recipe->offset)
//           {
//             dsds::Union(rep_map, origin_offset_recipe->origin_id, current);

//             if (!visited.contains(origin_offset_recipe->origin_id))
//             {
//               to_consider_queue.push(origin_offset_recipe->origin_id);
//               visited.at(origin_offset_recipe->origin_id) = true;
//             }
//           }
//         }
//       }
//     }
//   }
// }

void RefineLabel(std::string label)
{
  std::unordered_set<std::string> to_refine_set{label};
  std::queue<std::string> to_refine_queue({label});

  while (!to_refine_queue.empty())
  {
    auto current = to_refine_queue.front();
    to_refine_set.erase(current);
    to_refine_queue.pop();

    current = dsds::Find(rep_map, current);
    auto recipes = rep_map.at(current).contributed_recipes;

    // Check the recipes that current is part of.
    for (const auto &r1 : recipes)
    {
      const auto r1_cast = dynamic_cast<OffsetRecipe *>(r1.get());

      if (r1_cast == nullptr)
        continue;

      for (const auto &r2 : recipes)
      {
        const auto r2_cast = dynamic_cast<OffsetRecipe *>(r2.get());

        if (r2_cast == nullptr || r1_cast == r2_cast)
          continue;

        // the two recipes are different offset recipes

        const auto target1 = dsds::Find(rep_map, r1_cast->target_id);
        const auto target2 = dsds::Find(rep_map, r2_cast->target_id);

        if (target1 == target2)
          // Already identified as the same label.
          continue;

        if (r1_cast->offset == r2_cast->offset)
        {
          auto union_ret = dsds::Union(rep_map, target1, target2);
          const auto root = dsds::Find(rep_map, target1);

          if (union_ret && !to_refine_set.contains(root))
          {
            to_refine_set.insert(root);
            to_refine_queue.push(root);
          }
        }
      }
    }

    // current = dsds::Find(rep_map, current);
    // // Check the recipes contributing to current.
    // auto contributing_labels =
    //     rep_map.at(current).recipes |
    //     std::views::transform(
    //         [](const auto r)
    //         {
    //           return r->Dependencies() |
    //                  std::ranges::to<std::vector<std::string>>();
    //         }) |
    //     std::views::join |
    //     std::ranges::to<std::unordered_set<std::string>>();

    // for (auto contributing_label : contributing_labels)
    // {
    //   contributing_label = dsds::Find(rep_map, contributing_label);
    //   if (!to_refine_set.contains(contributing_label))
    //   {
    //     to_refine_set.insert(contributing_label);
    //     to_refine_queue.push(contributing_label);
    //   }
    // }
  }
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
    dsds::Create(rep_map, target_id);

    if (line.find("between") != std::string::npos)
    {
      auto left_id = tokens.at(3);
      auto right_id = tokens.at(5);
      dsds::Create(rep_map, left_id);
      dsds::Create(rep_map, right_id);

      auto mid_recipe =
          std::make_shared<BetweenRecipe>(left_id, target_id, right_id);
      auto mid_symmetry_recipe =
          std::make_shared<BetweenRecipe>(right_id, target_id, left_id);
      auto left_recipe =
          std::make_shared<ToTheLeftRecipe>(left_id, target_id, right_id);
      auto right_recipe =
          std::make_shared<ToTheRightRecipe>(left_id, target_id, right_id);

      auto &mid_node = rep_map.at(dsds::Find(rep_map, target_id));
      mid_node.recipes.insert(mid_recipe);
      mid_node.recipes.insert(mid_symmetry_recipe);
      // mid_node.contributed_recipes.insert(left_recipe);
      // mid_node.contributed_recipes.insert(right_recipe);

      // auto &left_node = rep_map.at(dsds::Find(rep_map, target_id));
      // left_node.recipes.insert(left_recipe);
      // left_node.contributed_recipes.insert(mid_recipe);
      // left_node.contributed_recipes.insert(mid_symmetry_recipe);
      // left_node.contributed_recipes.insert(right_recipe);

      // auto &right_node = rep_map.at(dsds::Find(rep_map, target_id));
      // right_node.recipes.insert(right_recipe);
      // right_node.contributed_recipes.insert((mid_recipe));
      // right_node.contributed_recipes.insert((mid_symmetry_recipe));
      // right_node.contributed_recipes.insert((left_recipe));
    }
    else if (line.find("from") != std::string::npos)
    {
      auto origin_id = tokens.at(4);
      dsds::Create(rep_map, origin_id);
      auto diff = ParseDiffPosition(tokens.at(2));

      auto target_recipe =
          std::make_shared<OffsetRecipe>(target_id, origin_id, diff.x, diff.y);
      // auto origin_recipe = std::make_shared<OffsetRecipe>(
      //     origin_id, target_id, -diff.x, -diff.y);

      auto &target_node = rep_map.at(dsds::Find(rep_map, target_id));
      target_node.recipes.insert(target_recipe);  // A is +x,-y from B
      // target_node.contributed_recipes.insert(origin_recipe);

      // auto &origin_node = rep_map.at(dsds::Find(rep_map, origin_id));
      // origin_node.recipes.insert(origin_recipe);  // B is -x,+y from A
      // origin_node.contributed_recipes.insert(target_recipe);
    }
    else  // concrete position provided
    {
      auto position_str = tokens.at(3);
      auto comma_idx = position_str.find(',');
      Pos pos{
          std::stoi(
              std::string(
                  position_str.begin(), position_str.begin() + comma_idx)),
          std::stoi(
              std::string(
                  position_str.begin() + comma_idx + 1, position_str.end()))};

      label_to_pos_map.emplace(target_id, pos);
    }
  }

  // std::println("{} locations total", recipe_map.size());

  // debug
  // PrintTransitiveBetweens();

  std::string target = argc > 1 ? argv[1] : "X";

  // SearchIdenticalLabels(target);

  RefineLabel(target);

  auto maybe_pos = FindPositionOfLabel(target);

  if (maybe_pos.has_value())
    std::println("\n{}", maybe_pos.value());
  else
    std::println("\nNo solution.");

  // debug
  // PrintIdentical();
}
