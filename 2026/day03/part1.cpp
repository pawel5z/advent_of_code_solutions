#include <iostream>
#include <memory>
#include <print>
#include <ranges>
#include <string>
#include <unordered_set>

#include "utils.h"

/**
 * Checks if point is an upper left corner of a square of the side_length in the
 * given set of trees.
 */
bool IsPartOfSquare(
    const Point<int> &point,
    const std::unordered_set<Point<int>> trees,
    int side_length)
{
  return trees.contains(Point<int>(point.x + side_length, point.y)) &&
         trees.contains(Point<int>(point.x, point.y + side_length)) &&
         trees.contains(
             Point<int>(point.x + side_length, point.y + side_length));
}

int main()
{
  std::unordered_set<Point<int>> trees;
  int width = 0, height = 0;

  std::string line;
  while (!std::cin.eof())
  {
    std::getline(std::cin, line);
    line = line |
           std::views::filter(
               [](const auto &v)
               {
                 return !IsWhitespace(v);
               }) |
           std::ranges::to<std::string>();

    if (line.empty())
    {
      break;
    }

    if (height == 0)
    {
      width = line.length();
    }

    for (const auto [x, c] : std::views::enumerate(line))
    {
      if (c == '#')
      {
        trees.emplace(x, height);
      }
    }

    height++;
  }

  std::println(
      "{} trees\nboard dimensions: {}x{}", trees.size(), width, height);

  size_t square_count = 0;
  for (const auto &[tree_number, tree] : std::views::enumerate(trees))
  {
    for (const auto &side_length : std::views::iota(
             1, std::min(width - 1 - tree.x, height - 1 - tree.y) + 1))
    {
      if (IsPartOfSquare(tree, trees, side_length))
      {
        square_count++;
      }
    }
  }

  std::println("{}", square_count);
}
