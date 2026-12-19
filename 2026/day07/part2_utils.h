#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>

#include "utils.h"

using Pos = Point<int>;
using LabelToPosMap = std::unordered_map<std::string, Pos>;

class Recipe
{
 public:
  virtual ~Recipe() = default;
  virtual std::optional<Pos> DeterminePosition(
      const LabelToPosMap &label_to_pos_map) const = 0;
  virtual std::generator<std::string> MissingDependencies(
      const LabelToPosMap &label_to_pos_map) const = 0;
};

/// A map between labels and their representatives.
/// value.second.first is the number of elements of the tree represented by
/// value.first
using RepMap = std::unordered_map<
    std::string,
    std::pair<
        std::string,
        std::pair<std::size_t, std::unordered_set<std::shared_ptr<Recipe>>>>>;

/// @brief Disjoint-set data structure
namespace dsds
{
bool Create(RepMap &rep_map, const std::string &id);
std::string Find(RepMap &rep_map, const std::string &id);
void Union(RepMap &rep_map, const std::string &id1, const std::string &id2);
}  // namespace dsds
