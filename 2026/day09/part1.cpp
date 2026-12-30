#include <iostream>
#include <print>
#include <ranges>
#include <unordered_map>

#include "utils.h"

std::size_t width = 0, height = 0;
std::unordered_map<Point<int>, char> board;

int GetBoardPrintTime()
{
  int print_time = 0;

  for (const auto &e : board)
  {
    int base_tile_print_time = 0;

    switch (e.second)
    {
      case '|':
        base_tile_print_time = 2;
        break;
      case '-':
        base_tile_print_time = 3;
        break;
      case 'F':
        base_tile_print_time = 5;
        break;
      case '7':
        base_tile_print_time = 7;
        break;
      case 'L':
        base_tile_print_time = 11;
        break;
      case 'J':
        base_tile_print_time = 13;
        break;
    }

    print_time += (1 + 1000 * e.first.x + e.first.y) * base_tile_print_time;
  }

  return print_time;
}

int main()
{
  std::string line;

  while (!std::cin.eof())
  {
    std::getline(std::cin, line);

    if (line.empty())
      break;

    if (height == 0)
      width = line.length();

    for (const auto &e : std::views::enumerate(line))
    {
      board.emplace(
          Point<int>{(int)std::get<0>(e), (int)height}, std::get<1>(e));
    }

    height++;
  }

  // debug
  std::println("{}x{}", width, height);

  std::println("{}", GetBoardPrintTime());
}
