#include <iostream>
#include <iterator>
#include <print>
#include <unordered_map>

int main()
{
  const std::string pattern = "roygbv";
  std::unordered_map<char, int> waypoint_positions;

  for (auto waypoint = pattern.begin(); waypoint != pattern.end(); waypoint++)
  {
    waypoint_positions[*waypoint] = std::distance(pattern.begin(), waypoint);
  }

  int current_position = 0;
  int total_distance = 0;

  while (!std::cin.eof() && !std::cin.fail())
  {
    char next_waypoint;
    std::cin >> next_waypoint;
    if (std::cin.fail())
    {
      break;
    }

    int next_waypoint_position = waypoint_positions.at(next_waypoint);
    int distance = next_waypoint_position - current_position;
    if (distance <= 0)
    {
      distance += (int)pattern.length();
    }
    // debug
    // std::println("{}", distance);

    total_distance += distance;
    current_position = next_waypoint_position;
  }

  std::println("{}", total_distance);
}
