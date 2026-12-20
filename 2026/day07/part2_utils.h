#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "utils.h"

using Pos = Point<int>;
using LabelToPosMap = std::unordered_map<std::string, Pos>;

class Recipe;

struct Node
{
  std::string id;
  std::size_t size;
  std::unordered_set<std::shared_ptr<Recipe>> recipes;
  std::unordered_set<std::shared_ptr<Recipe>> contributed_recipes;
};

/// A map between labels and their representatives.
using RepMap = std::unordered_map<std::string, Node>;

class Recipe
{
 public:
  virtual ~Recipe() = default;
  virtual std::optional<Pos> DeterminePosition(
      const LabelToPosMap &label_to_pos_map) const = 0;
  virtual std::generator<std::string> Dependencies() const = 0;
  std::generator<std::string> MissingDependencies(
      const LabelToPosMap &label_to_pos_map, RepMap &rep_map);
  /**
   * Labels whose coordinates can be obtained with this recipe.
   */
  virtual std::generator<std::string> Inferred() const = 0;
};

/// @brief Disjoint-set data structure
namespace dsds
{
bool Create(RepMap &rep_map, const std::string &id);
std::string Find(RepMap &rep_map, const std::string &id);
bool Union(RepMap &rep_map, const std::string &id1, const std::string &id2);
}  // namespace dsds
