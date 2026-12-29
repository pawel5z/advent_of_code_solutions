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

void AddVariableColumn(Mat &mat)
{
  for (auto &row : mat)
  {
    row.insert(row.end() - 1, 0);
  }
}

void EnsureLabel(const std::string &label)
{
  if (label_to_idx_map.contains(label))
    return;

  label_to_idx_map.emplace(label, label_to_idx_map.size());
  AddVariableColumn(xs);
  AddVariableColumn(ys);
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
    EnsureLabel(target_id);
    xs.emplace_back(std::vector<float>(label_to_idx_map.size() + 1));
    ys.emplace_back(std::vector<float>(label_to_idx_map.size() + 1));
    auto x_row = xs.end() - 1;
    auto y_row = ys.end() - 1;

    if (line.find("between") != std::string::npos)
    {
      auto left_id = tokens.at(3);
      auto right_id = tokens.at(5);
      EnsureLabel(left_id);
      EnsureLabel(right_id);
      x_row->at(label_to_idx_map.at(target_id)) = 2;
      x_row->at(label_to_idx_map.at(left_id)) = -1;
      x_row->at(label_to_idx_map.at(right_id)) = -1;
      *(x_row->end() - 1) = 0;
      y_row->at(label_to_idx_map.at(target_id)) = 2;
      y_row->at(label_to_idx_map.at(left_id)) = -1;
      y_row->at(label_to_idx_map.at(right_id)) = -1;
      *(y_row->end() - 1) = 0;
    }
    else if (line.find("from") != std::string::npos)
    {
      auto origin_id = tokens.at(4);
      EnsureLabel(origin_id);
      auto offset = ParseOffset(tokens.at(2));
      x_row->at(label_to_idx_map.at(target_id)) = 1;
      x_row->at(label_to_idx_map.at(origin_id)) = -1;
      *(x_row->end() - 1) = offset.x;
      y_row->at(label_to_idx_map.at(target_id)) = 1;
      y_row->at(label_to_idx_map.at(origin_id)) = -1;
      *(y_row->end() - 1) = offset.y;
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
      x_row->at(label_to_idx_map.at(target_id)) = 1;
      *(x_row->end() - 1) = pos.x;
      y_row->at(label_to_idx_map.at(target_id)) = 1;
      *(y_row->end() - 1) = pos.y;
    }
  }

  // debug
  std::println("Before Gauss elimination");
  std::println("x equations:");
  for (const auto &row : xs)
    std::println("{}", row);
  std::println("y equations:");
  for (const auto &row : ys)
    std::println("{}", row);

  ComputeRowEchelonForm(xs);
  ComputeRowEchelonForm(ys);

  // debug
  std::println("After Gauss elimination");
  std::println("x equations:");
  for (const auto &row : xs)
    std::println("{}", row);
  std::println("y equations:");
  for (const auto &row : ys)
    std::println("{}", row);

  std::string target = argc > 1 ? argv[1] : "X";

  // TODO read result
  // auto maybe_pos = FindPositionOfLabel(target);

  // if (maybe_pos.has_value())
  //   std::println("\n{}", maybe_pos.value());
  // else
  //   std::println("\nNo solution.");
}
