#include <algorithm>
#include <cassert>
#include <iostream>
#include <print>
#include <queue>
#include <ranges>
#include <set>
#include <unordered_map>
#include <unordered_set>

#include "utils.h"

using Id = std::size_t;
using PositionToIdMap = std::unordered_map<Point<int>, Id>;
using IdToPositionMap = std::unordered_map<Id, Point<int>>;

std::unordered_map<Id, std::unordered_set<Id>> connections;

std::generator<Point<int>> GetPositionCandidates(
    Id light,
    const PositionToIdMap &position_to_id,
    const IdToPositionMap &id_to_position)
{
  auto placed_neighbors = connections.at(light) |
                          std::views::filter(
                              [&id_to_position](const auto neighbor)
                              {
                                return id_to_position.contains(neighbor);
                              }) |
                          std::ranges::to<std::vector<Id>>();

  switch (placed_neighbors.size())
  {
    case 0:
      assert(false);  // Shouldn't happen, because the first 3 light positions
                      // are given.
      co_yield {Point<int>{0, 0}};
      co_return;
    case 1:
    {
      auto [x, y] = id_to_position.at(placed_neighbors.at(0));
      co_yield std::ranges::elements_of(
          NeighborDiffs<int>() |
          std::views::filter(
              [&](const auto &diff)
              {
                return !position_to_id.contains(
                    Point<int>{x + diff.x, y + diff.y});
              }) |
          std::views::transform(
              [&](const auto &diff)
              {
                return Point<int>{x + diff.x, y + diff.y};
              }));
      co_return;
    }
    case 2:
    case 3:
    {
      auto n1_pos = id_to_position.at(placed_neighbors.at(0)),
           n2_pos = id_to_position.at(placed_neighbors.at(1));

      if (n1_pos.ManhattanDistance(n2_pos) != 2)
        co_return;

      if (n1_pos.x == n2_pos.x)
      {
        Point<int> candidate{n1_pos.x, (n1_pos.y + n2_pos.y) / 2};

        if (!position_to_id.contains(candidate))
          co_yield candidate;
      }
      else if (n1_pos.y == n2_pos.y)
      {
        Point<int> candidate{(n1_pos.x + n2_pos.x) / 2, n1_pos.y};

        if (!position_to_id.contains(candidate))
          co_yield candidate;
      }
      else
      {
        if (n1_pos.x > n2_pos.x)
          std::swap(n1_pos, n2_pos);

        Point<int> candidate{n1_pos.x, n2_pos.y};

        if (!position_to_id.contains(candidate))
          co_yield candidate;

        candidate = {n2_pos.x, n1_pos.y};

        if (!position_to_id.contains(candidate))
          co_yield candidate;
      }

      co_return;
    }
    default:
      co_return;
  }
}

int GetLightSortingScore(Id light, const IdToPositionMap &id_to_position)
{
  return connections.at(light).size() +
         std::ranges::fold_left(
             connections.at(light) |
                 std::views::transform(
                     [&](const auto &neighbor)
                     {
                       return id_to_position.contains(neighbor) ? 10 : 0;
                     }),
             0, std::plus<int>());
}

std::tuple<bool, PositionToIdMap, IdToPositionMap> FindPlacement(
    PositionToIdMap position_to_id,
    IdToPositionMap id_to_position,
    std::unordered_set<Id> remaining_lights)
{
  std::print("\rRemaining lights: {}   ", remaining_lights.size());

  if (!remaining_lights.size())
  {
    return {true, position_to_id, id_to_position};
  }

  auto current_light = *std::max_element(
      remaining_lights.begin(), remaining_lights.end(),
      [&id_to_position](const auto &a, const auto &b)
      {
        return GetLightSortingScore(a, id_to_position) <
               GetLightSortingScore(b, id_to_position);
      });
  remaining_lights.erase(current_light);

  for (const auto &candidate_position :
       GetPositionCandidates(current_light, position_to_id, id_to_position))
  {
    // place and check
    position_to_id[candidate_position] = current_light;
    id_to_position[current_light] = candidate_position;
    assert(position_to_id.size() == id_to_position.size());
    auto result =
        FindPlacement(position_to_id, id_to_position, remaining_lights);

    if (std::get<0>(result))
    {
      return result;
    }

    // roll back
    position_to_id.erase(candidate_position);
    id_to_position.erase(current_light);
  }

  return {false, position_to_id, id_to_position};
}

std::tuple<bool, PositionToIdMap, IdToPositionMap> FindPlacement()
{
  const std::unordered_set<Id> placed{1, 2, 3};
  return FindPlacement(
      // for example.input
      //   {
      //       {{11, 20}, 1},
      //       {{10, 22}, 2},
      //       {{12, 20}, 3},
      //   },
      //   {
      //       {1, {11, 20}},
      //       {2, {10, 22}},
      //       {3, {12, 20}},
      //   },

      // for puzzle.input
      {
          {{47, 30}, 1},
          {{29, 59}, 2},
          {{56, 35}, 3},
      },
      {
          {1, {47, 30}},
          {2, {29, 59}},
          {3, {56, 35}},
      },

      std::views::keys(connections) |
          std::views::filter(
              [&](const auto &light)
              {
                return !placed.contains(light);
              }) |
          std::ranges::to<std::unordered_set<Id>>());
}

int main()
{
  std::string line;

  while (!std::cin.eof())
  {
    std::getline(std::cin, line);

    if (line.empty())
    {
      break;
    }

    auto dash_pos = line.find('-');
    Id light_id = std::stoul(line.substr(0, dash_pos));

    if (!connections.contains(light_id))
    {
      connections.emplace(light_id, std::unordered_set<Id>{});
    }

    for (const auto &neighbor_str : Tokenize(
             std::string_view(line.begin() + dash_pos + 1, line.end()), ','))
    {
      const auto neighbor_id = std::stoul(neighbor_str);
      connections.at(light_id).insert(neighbor_id);

      if (!connections.contains(neighbor_id))
      {
        connections.emplace(neighbor_id, std::unordered_set<Id>{});
      }
      connections.at(neighbor_id).insert(light_id);
    }
  }

  std::println("{} lights", connections.size());

  {
    auto light_ids = std::views::keys(connections);
    auto light_ids_vec = std::vector<Id>(light_ids.begin(), light_ids.end());
    std::sort(light_ids_vec.begin(), light_ids_vec.end());
    for (const auto &[i, light_id] : std::views::enumerate(light_ids_vec))
    {
      if (i + 1 != light_id)
      {
        std::println(
            "Light id not following incremental pattern: {}", light_id);
        break;
      }
    }
  }

  const auto [success, position_to_id, id_to_position] = FindPlacement();
  std::println(
      "\n{}",
      //   id_to_position.at(7)  // for example.input
      id_to_position.at(2026)  // for puzzle.input
  );
}
