#include <algorithm>
#include <iostream>
#include <print>
#include <ranges>
#include <stack>
#include <unordered_map>
#include <unordered_set>

#include "utils.h"

std::size_t width = 0, height = 0;
std::unordered_map<Point<int>, char> board;

int64_t GetBoardPrintTime()
{
  int64_t print_time = 0;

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

void PrintBoard()
{
  for (const auto y : std::views::iota(0u, height))
  {
    for (const auto x : std::views::iota(0u, width))
    {
      std::print("{}", board.at({(int)x, (int)y}));
    }

    std::println("");
  }
}

void DeduceTraces()
{
  using namespace std::literals::string_literals;

  std::unordered_set<Point<int>> remaining =
      std::views::keys(board) |
      std::views::filter(
          [](const auto &pos)
          {
            return board.at(pos) == '.';
          }) |
      std::ranges::to<std::unordered_set<Point<int>>>();

  bool modified;

  do
  {
    modified = false;

    for (auto pos_it = remaining.begin(); pos_it != remaining.end();)
    {
      const auto pos = *pos_it;
      Point<int> up = {pos.x, pos.y - 1}, down = {pos.x, pos.y + 1},
                 left = {pos.x - 1, pos.y}, right = {pos.x + 1, pos.y};

      if (((!board.contains(up) || "#-LJ"s.contains(board.at(up))) &&
           (!board.contains(left) || "#|7J"s.contains(board.at(left)))) ||
          (board.contains(right) && "7J-"s.contains(board.at(right)) &&
           board.contains(down) && "LJ|"s.contains(board.at(down))))
      // F placement
      {
        board.at(pos) = 'F';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else if (
          ((!board.contains(up) || "#-LJ"s.contains(board.at(up))) &&
           (!board.contains(right) || "#|FL"s.contains(board.at(right)))) ||
          (board.contains(left) && "FL-"s.contains(board.at(left)) &&
           board.contains(down) && "LJ|"s.contains(board.at(down))))
      // 7 placement
      {
        board.at(pos) = '7';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else if (
          ((!board.contains(down) || "#-F7"s.contains(board.at(down))) &&
           (!board.contains(left) || "#|7J"s.contains(board.at(left)))) ||
          (board.contains(right) && "7J-"s.contains(board.at(right)) &&
           board.contains(up) && "F7|"s.contains(board.at(up))))
      // L placement
      {
        board.at(pos) = 'L';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else if (
          ((!board.contains(down) || "#-F7"s.contains(board.at(down))) &&
           (!board.contains(right) || "#|FL"s.contains(board.at(right)))) ||
          (board.contains(left) && "FL-"s.contains(board.at(left)) &&
           board.contains(up) && "F7|"s.contains(board.at(up))))
      // J placement
      {
        board.at(pos) = 'J';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else if (
          ((!board.contains(left) || "#|7J"s.contains(board.at(left))) &&
           (!board.contains(right) || "#|FL"s.contains(board.at(right)))) ||
          (board.contains(up) && "F7|"s.contains(board.at(up)) &&
           board.contains(down) && "LJ|"s.contains(board.at(down))))
      // | placement
      {
        board.at(pos) = '|';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else if (
          ((!board.contains(up) || "#-LJ"s.contains(board.at(up))) &&
           (!board.contains(down) || "#-F7"s.contains(board.at(down)))) ||
          (board.contains(left) && "FL-"s.contains(board.at(left)) &&
           board.contains(right) && "7J-"s.contains(board.at(right))))
      // - placement
      {
        board.at(pos) = '-';
        pos_it = remaining.erase(pos_it);
        modified = true;
      }
      else
      {
        pos_it++;
      }
    }

  } while (modified);
}

std::size_t CountKnownNeighbours(
    const std::unordered_map<Point<int>, char> &board, const Point<int> &pos)
{
  std::size_t count = 0;

  for (const auto &offset : NeighborDiffs<int>())
  {
    const Point<int> neighbor = {pos.x + offset.x, pos.y + offset.y};

    if (board.contains(neighbor) && board.at(neighbor) != '.')
      count++;
  }

  return count;
}

std::string GetCandidateTiles(
    const std::unordered_map<Point<int>, char> &board, const Point<int> &pos)
{
  using namespace std::literals::string_literals;

  std::string candidates = "F7LJ-|";
  Point<int> up = {pos.x, pos.y - 1}, down = {pos.x, pos.y + 1},
             left = {pos.x - 1, pos.y}, right = {pos.x + 1, pos.y};

  if (board.contains(up))
  {
    switch (board.at(up))
    {
      case 'F':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '7':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'L':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'J':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
    }
  }
  else
  {
    candidates = candidates |
                 std::views::filter(
                     [](const auto &c)
                     {
                       return "F7-"s.contains(c);
                     }) |
                 std::ranges::to<std::string>();
  }

  if (board.contains(down))
  {
    switch (board.at(down))
    {
      case 'F':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '7':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'L':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'J':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
    }
  }
  else
  {
    candidates = candidates |
                 std::views::filter(
                     [](const auto &c)
                     {
                       return "LJ-"s.contains(c);
                     }) |
                 std::ranges::to<std::string>();
  }

  if (board.contains(left))
  {
    switch (board.at(left))
    {
      case 'F':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '7':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'L':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'J':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
    }
  }
  else
  {
    candidates = candidates |
                 std::views::filter(
                     [](const auto &c)
                     {
                       return "FL|"s.contains(c);
                     }) |
                 std::ranges::to<std::string>();
  }

  if (board.contains(right))
  {
    switch (board.at(right))
    {
      case 'F':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '7':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'L':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case 'J':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;
    }
  }
  else
  {
    candidates = candidates |
                 std::views::filter(
                     [](const auto &c)
                     {
                       return "7J|"s.contains(c);
                     }) |
                 std::ranges::to<std::string>();
  }

  return candidates;
}

bool FindSolution()
{
  std::stack<std::pair<Point<int>, char>> guesses;
  std::unordered_set<Point<int>> remaining =
      board |
      std::views::filter(
          [](const auto &e)
          {
            return e.second == '.';
          }) |
      std::views::transform(
          [](const auto &e)
          {
            return e.first;
          }) |
      std::ranges::to<std::unordered_set<Point<int>>>();

  if (remaining.empty())
  {
    return true;
  }

  const auto first_pos = std::ranges::max(
      remaining,
      [](const auto &p1, const auto &p2)
      {
        return CountKnownNeighbours(board, p1) <
               CountKnownNeighbours(board, p2);
      });

  auto candidates = GetCandidateTiles(board, first_pos);

  for (const auto &candidate : candidates)
    guesses.push({first_pos, candidate});

  while (!guesses.empty())
  {
    auto [pos, tile] = guesses.top();
    guesses.pop();
    board.at(pos) = tile;
    remaining.erase(pos);

    if (remaining.empty())
    {
      return true;
    }

    const auto next_pos = std::ranges::max(
        remaining,
        [](const auto &p1, const auto &p2)
        {
          return CountKnownNeighbours(board, p1) <
                 CountKnownNeighbours(board, p2);
        });

    auto candidates = GetCandidateTiles(board, next_pos);

    if (candidates.empty())
    {
      board.at(pos) = '.';
      remaining.insert(pos);
      continue;
    }

    for (const auto &candidate : candidates)
      guesses.push({next_pos, candidate});
  }

  return false;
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

  std::println("{}x{}", width, height);
  // debug
  //   PrintBoard();

  DeduceTraces();

  if (!FindSolution())
    std::println("No solution");

  // debug
  //   std::println("");
  PrintBoard();

  std::println("{}", GetBoardPrintTime());
}
