#include "part2_utils.h"

std::generator<std::string> Recipe::MissingDependencies(
    const LabelToPosMap &label_to_pos_map, RepMap &rep_map)
{
  for (const auto dep : Dependencies())
  {
    const auto root_id = dsds::Find(rep_map, dep);
    if (!label_to_pos_map.contains(root_id))
      co_yield root_id;
  }
}

namespace dsds
{

bool Create(RepMap &rep_map, const std::string &id)
{
  if (rep_map.contains(id))
    return false;

  rep_map.emplace(
      id, Node{
              std::string(id), 1, std::unordered_set<std::shared_ptr<Recipe>>{},
              std::unordered_set<std::shared_ptr<Recipe>>{}});
  return true;
}

std::string Find(RepMap &rep_map, const std::string &id)
{
  if (rep_map.at(id).id == id)
    return id;

  auto root_id = rep_map.at(id).id;

  // find root
  while (rep_map.at(root_id).id != root_id)
    root_id = rep_map.at(root_id).id;

  auto node_id = id;

  // append all recipes to root
  while (node_id != root_id)
  {
    const auto parent_id = rep_map.at(node_id).id;
    rep_map.at(root_id).recipes.insert_range(rep_map.at(node_id).recipes);
    rep_map.at(root_id).contributed_recipes.insert_range(
        rep_map.at(node_id).contributed_recipes);
    node_id = parent_id;
  }

  node_id = id;

  // set root as the representative of nodes on the path beginning at id
  while (node_id != root_id)
  {
    const auto parent_id = rep_map.at(node_id).id;
    rep_map.at(node_id) = rep_map.at(root_id);
    node_id = parent_id;
  }

  return root_id;
}

bool Union(RepMap &rep_map, const std::string &id1, const std::string &id2)
{
  auto &root1 = rep_map.at(Find(rep_map, id1));
  auto &root2 = rep_map.at(Find(rep_map, id2));

  if (root1.id == root2.id)
    return false;

  auto total_count = root1.size + root2.size;

  if (root1.size < root2.size)
  {
    root2.size = total_count;
    root2.recipes.insert_range(root1.recipes);
    root2.contributed_recipes.insert_range(root1.contributed_recipes);
    rep_map.at(root1.id) = root2;
  }
  else
  {
    root1.size = total_count;
    root1.recipes.insert_range(root2.recipes);
    root1.contributed_recipes.insert_range(root2.contributed_recipes);
    rep_map.at(root2.id) = root1;
  }
  return true;
}

}  // namespace dsds
