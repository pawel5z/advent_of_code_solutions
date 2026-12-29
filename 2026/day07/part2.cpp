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

void DivideRow(std::vector<float> &row, float divisor)
{
  for (auto &e : row)
    e /= divisor;
}

void AddScaledRow(std::vector<float> &r1, const std::vector<float> &r2, float s)
{
  assert(r1.size() == r2.size());
  for (const auto i : std::views::iota(0u, r1.size()))
    r1.at(i) += r2.at(i) * s;
}

void ComputeRowEchelonForm(Mat &matrix)
{
  const auto row_count = matrix.size();
  const auto col_count = matrix.at(0).size();
  std::unordered_set<std::size_t> used_rows;

  for (const auto c :
       std::ranges::views::iota(0u, col_count - 1))  // skip value column
  {
    // Find row with the highest absolute value in column c.
    auto max_row_idx = std::ranges::max(
        std::views::iota(0u, row_count) | std::views::filter(
                                              [&](const auto &i)
                                              {
                                                return !used_rows.contains(i);
                                              }),
        [&](const auto &i, const auto &j)
        {
          return std::abs(matrix.at(i).at(c)) < std::abs(matrix.at(j).at(c));
        });
    auto &max_row = matrix.at(max_row_idx);

    if (max_row.at(c) == 0)
      continue;

    // Ensure row[c] is 1.
    DivideRow(max_row, max_row.at(c));

    // Zero column c of other rows.
    for (auto &row : matrix)
    {
      if (&row == &max_row || row.at(c) == 0)
        continue;

      AddScaledRow(row, max_row, -row.at(c));
    }

    used_rows.insert(max_row_idx);
  }
}

bool IsSolved(const std::vector<float> row)
{
  bool non_zero_found = false;

  for (const auto &e : std::views::take(row, row.size() - 1))
  {
    bool current_non_zero = e != 0;

    if (non_zero_found && current_non_zero)
      return false;

    non_zero_found = non_zero_found || current_non_zero;
  }

  return non_zero_found;
}

std::optional<float> GetResult(const Mat &matrix, std::size_t idx)
{
  for (const auto &row : matrix | std::views::filter(
                                      [&](const auto &row)
                                      {
                                        return IsSolved(row) &&
                                               row.at(idx) != 0;
                                      }))
  {
    return *(row.end() - 1);
  }

  return std::nullopt;
}

std::optional<Point<float>> GetResult(const std::string &label)
{
  if (!label_to_idx_map.contains(label))
    return std::nullopt;

  const auto idx = label_to_idx_map.at(label);

  const auto x = GetResult(xs, idx);

  if (!x.has_value())
    return std::nullopt;

  const auto y = GetResult(ys, idx);

  if (!y.has_value())
    return std::nullopt;

  return Point<float>{x.value(), y.value()};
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
  // std::println("Before Gauss elimination");
  // std::println("x equations:");
  // for (const auto &row : xs)
  //   std::println("{}", row);
  // std::println("y equations:");
  // for (const auto &row : ys)
  //   std::println("{}", row);

  ComputeRowEchelonForm(xs);
  ComputeRowEchelonForm(ys);

  // debug
  // std::println("After Gauss elimination");
  // std::println("x equations:");
  // for (const auto &row : xs)
  //   std::println("{}", row);
  // std::println("y equations:");
  // for (const auto &row : ys)
  //   std::println("{}", row);

  std::string target = argc > 1 ? argv[1] : "X";

  auto maybe_pos = GetResult(target);

  if (maybe_pos.has_value())
    std::println("{}", maybe_pos.value());
  else
    std::println("No solution.");
}
