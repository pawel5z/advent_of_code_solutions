#include "part2_utils.h"

namespace dsds
{
bool Create(RepMap &rep_map, const std::string &id)
{
  if (rep_map.contains(id))
    return false;

  rep_map.emplace(
      id,
      std::make_pair(
          std::string(id),
          std::make_pair(1, std::unordered_set<std::shared_ptr<Recipe>>{})));
  return true;
}

std::string Find(RepMap &rep_map, const std::string &id)
{
  if (rep_map.at(id).first == id)
    return id;

  auto root_id = rep_map.at(id).first;

  // find root
  while (rep_map.at(root_id).first != root_id)
    root_id = rep_map.at(root_id).first;

  auto node_id = rep_map.at(id).first;

  // append all recipes to root
  while (node_id != root_id)
  {
    const auto &parent_id = rep_map.at(node_id).first;
    rep_map.at(root_id).second.second.insert_range(
        rep_map.at(node_id).second.second);
    node_id = parent_id;
  }

  node_id = rep_map.at(id).first;

  // set root as the representative of nodes on path beginning at id
  while (node_id != root_id)
  {
    const auto &parent_id = rep_map.at(node_id).first;
    rep_map.at(node_id) = rep_map.at(root_id);
    node_id = parent_id;
  }

  return root_id;
}

void Union(RepMap &rep_map, const std::string &id1, const std::string &id2)
{
  auto &root1 = rep_map.at(Find(rep_map, id1));
  auto &root2 = rep_map.at(Find(rep_map, id2));

  if (root1.first == root2.first)
    return;

  auto total_count = root1.second.first + root2.second.first;

  if (root1.second.first < root2.second.first)
  {
    rep_map.at(root1.first) = {root2.first, {total_count, root2.second.second}};
  }
  else
  {
    rep_map.at(root2.first) = {root1.first, {total_count, root1.second.second}};
  }
}
}  // namespace dsds
