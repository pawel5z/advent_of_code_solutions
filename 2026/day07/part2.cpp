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

#include "utils.h"

using Mat = std::vector<std::vector<float>>;

std::unordered_map<std::string, std::size_t> label_to_idx_map;
Mat xs;
Mat ys;

Point<int> ParseOffset(std::string_view offset_str)
{
  auto comma_idx = offset_str.find(',');
  auto dx_str = std::string(offset_str.begin(), offset_str.begin() + comma_idx);
  auto dy_str =
      std::string(offset_str.begin() + comma_idx + 1, offset_str.end());
  auto dx_mul = dx_str.at(0) == '+' ? 1 : -1,
       dy_mul = dy_str.at(0) == '+' ? 1 : -1;
  dx_str.erase(0, 1);
  dy_str.erase(0, 1);
  return {std::stoi(dx_str) * dx_mul, std::stoi(dy_str) * dy_mul};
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

    if (line.find("between") != std::string::npos)
    {
      auto left_id = tokens.at(3);
      auto right_id = tokens.at(5);
    }
    else if (line.find("from") != std::string::npos)
    {
      auto origin_id = tokens.at(4);
      auto offset = ParseOffset(tokens.at(2));
    }
    else  // concrete position provided
    {
      auto position_str = tokens.at(3);
      auto comma_idx = position_str.find(',');
      Point<int> pos{
          std::stoi(
              std::string(
                  position_str.begin(), position_str.begin() + comma_idx)),
          std::stoi(
              std::string(
                  position_str.begin() + comma_idx + 1, position_str.end()))};
    }
  }

  std::string target = argc > 1 ? argv[1] : "X";

  // auto maybe_pos = FindPositionOfLabel(target);

  // if (maybe_pos.has_value())
  //   std::println("\n{}", maybe_pos.value());
  // else
  //   std::println("\nNo solution.");
}
