#include <iostream>
#include <iterator>
#include <print>
#include <unordered_map>
#include <unordered_set>

int main()
{
  const std::string pattern = "roygbv";
  std::unordered_map<char, int> waypoint_positions;

  for (auto waypoint = pattern.begin(); waypoint != pattern.end(); waypoint++)
  {
    waypoint_positions[*waypoint] = std::distance(pattern.begin(), waypoint);
  }

  std::unordered_map<char, int> waypoint_occurrence_count;
  while (!std::cin.eof() && !std::cin.fail())
  {
    char waypoint;
    std::cin >> waypoint;
    if (std::cin.fail())
    {
      break;
    }
    try
    {
      waypoint_occurrence_count.at(waypoint)++;
    }
    catch (std::out_of_range)
    {
      waypoint_occurrence_count[waypoint] = 1;
    }
  }

  std::unordered_set<char> available_waypoints;
  for (const auto &kv : waypoint_occurrence_count)
  {
    available_waypoints.insert(kv.first);
  }

  int total_distance = 0;
  int current_position = 0;

  while (available_waypoints.size() > 0)
  {
    auto furthest_waypoint = *std::max_element(
        available_waypoints.begin(), available_waypoints.end(),
        [&](const auto &a, const auto &b)
        {
          int distance_a = waypoint_positions[a] - current_position;
          if (distance_a <= 0) distance_a += pattern.size();
          int distance_b = waypoint_positions[b] - current_position;
          if (distance_b <= 0) distance_b += pattern.size();
          return distance_a < distance_b;
        });

    int furthest_waypoint_distance =
        waypoint_positions.at(furthest_waypoint) - current_position;
    if (furthest_waypoint_distance <= 0)
    {
      furthest_waypoint_distance += pattern.size();
    }

    total_distance += furthest_waypoint_distance;
    current_position = waypoint_positions.at(furthest_waypoint);
    available_waypoints.erase(furthest_waypoint);

    if (--waypoint_occurrence_count.at(furthest_waypoint) == 0)
    {
      continue;
    }

    total_distance +=
        pattern.length() * waypoint_occurrence_count.at(furthest_waypoint);
  }

  std::println("{}", total_distance);
}
