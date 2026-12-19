#include "union_find.h"

bool Create(RepMap &rep_map, const std::string &id)
{
  if (rep_map.contains(id))
    return false;

  rep_map.emplace(
      id, std::make_pair<std::string, std::size_t>(std::string(id), 1));
  return true;
}

const std::string &Find(RepMap &rep_map, const std::string &id)
{
  auto &root = rep_map.at(id);

  while (root.first != id)
    root = rep_map.at(root.first);

  auto node = rep_map.at(id);

  while (node.first != root.first)
  {
    const auto parent = rep_map.at(node.first);
    rep_map.at(node.first) = root;
    node = parent;
  }

  return root.first;
}

void Union(RepMap &rep_map, const std::string &id1, const std::string &id2)
{
  auto &root1 = rep_map.at(Find(rep_map, id1));
  auto &root2 = rep_map.at(Find(rep_map, id2));

  if (root1.first == root2.first)
    return;

  auto total_count = root1.second + root2.second;

  if (root1.second < root2.second)
  {
    rep_map.at(root1.first) = {root2.first, total_count};
  }
  else
  {
    rep_map.at(root2.first) = {root1.first, total_count};
  }
}
