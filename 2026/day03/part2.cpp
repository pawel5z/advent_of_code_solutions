#include <iostream>
#include <memory>
#include <print>
#include <ranges>
#include <string>
#include <unordered_set>

#include "utils.h"

/**
 * Checks if point is an upper left corner of a square of the side_length in the
 * given set of trees. The hop represents the rotation of the square.
 */
bool IsPartOfSquare(
    const Point<int> &point,
    const std::unordered_set<Point<int>> trees,
    int side_length,
    int hop)
{
  int counter_hop = side_length - hop;
  return trees.contains(Point<int>(point.x + counter_hop, point.y + hop)) &&
         trees.contains(
             Point<int>(
                 point.x + counter_hop - hop, point.y + hop + counter_hop)) &&
         trees.contains(Point<int>(point.x - hop, point.y + counter_hop));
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
    std::print("\rConsidering tree no. {}", tree_number);

    for (const auto &side_length : std::views::iota(1, height - tree.y))
    {
      for (const auto &left_bound : std::views::iota(
               std::max(0, tree.x - (side_length - 1)), tree.x + 1))
      {
        auto hop = tree.x - left_bound;
        if (IsPartOfSquare(tree, trees, side_length, hop))
        {
          square_count++;
        }
      }
    }
  }

  std::println("\n{}", square_count);
}
