#include <functional>
#include <iostream>
#include <print>
#include <ranges>
#include <unordered_map>

#include "utils.h"

using Position = Point<int>;
using LocationMap = std::unordered_map<std::string, Position>;

using Instruction = std::function<Position()>;
using InstructionMap = std::unordered_map<std::string, Instruction>;

InstructionMap instruction_map;
LocationMap location_map;

Position ParseDiffPosition(std::string_view diff_str)
{
  auto comma_idx = diff_str.find(',');
  auto dx_str = std::string(diff_str.begin(), diff_str.begin() + comma_idx);
  auto dy_str = std::string(diff_str.begin() + comma_idx + 1, diff_str.end());
  auto dx_mul = dx_str.at(0) == '+' ? 1 : -1,
       dy_mul = dy_str.at(0) == '+' ? 1 : -1;
  dx_str.erase(0, 1);
  dy_str.erase(0, 1);
  return Position{std::stoi(dx_str) * dx_mul, std::stoi(dy_str) * dy_mul};
}

int main()
{
  std::string line;

  while (!std::cin.eof())
  {
    std::getline(std::cin, line);

    if (line.empty())
      break;

    const auto &tokens =
        Tokenize(line, ' ') | std::ranges::to<std::vector<std::string>>();
    std::string location = tokens.at(0);

    if (line.find("between") != std::string::npos)
    {
      auto l1 = tokens.at(3);
      auto l2 = tokens.at(5);
      instruction_map.emplace(
          location,
          [l1, l2]()
          {
            if (!location_map.contains(l1))
              location_map.emplace(l1, instruction_map.at(l1)());

            if (!location_map.contains(l2))
              location_map.emplace(l2, instruction_map.at(l2)());

            auto pos1 = location_map.at(l1);
            auto pos2 = location_map.at(l2);
            return Position{(pos1.x + pos2.x) / 2, (pos1.y + pos2.y) / 2};
          });
    }
    else if (line.find("from") != std::string::npos)
    {
      auto from_location = tokens.at(4);
      auto diff = ParseDiffPosition(tokens.at(2));
      instruction_map.emplace(
          location,
          [from_location, diff]()
          {
            if (!location_map.contains(from_location))
              location_map.emplace(
                  from_location, instruction_map.at(from_location)());

            auto pos1 = location_map.at(from_location);
            return Position{pos1.x + diff.x, pos1.y + diff.y};
          });
    }
    else  // concrete position provided
    {
      auto position_str = tokens.at(3);
      auto comma_idx = position_str.find(',');
      location_map.emplace(
          location,
          Position{
              std::stoi(
                  std::string(
                      position_str.begin(), position_str.begin() + comma_idx)),
              std::stoi(
                  std::string(
                      position_str.begin() + comma_idx + 1,
                      position_str.end()))});
    }
  }

  std::println("{}", instruction_map.at("SHOVEL")());
}
