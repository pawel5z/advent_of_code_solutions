#include <algorithm>
#include <chrono>
#include <iostream>
#include <print>
#include <queue>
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
      case '7':
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;

      case '#':
      case 'L':
      case 'J':
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "F7-"s.contains(c);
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
      case '#':
      case 'F':
      case '7':
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "LJ-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;

      case 'L':
      case 'J':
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
      case 'L':
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J-"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;

      case '#':
      case '7':
      case 'J':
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
      case '#':
      case 'F':
      case 'L':
      case '|':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "7J|"s.contains(c);
                         }) |
                     std::ranges::to<std::string>();
        break;

      case '7':
      case 'J':
      case '-':
        candidates = candidates |
                     std::views::filter(
                         [](const auto &c)
                         {
                           return "FL-"s.contains(c);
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

int TileSelectionRank(
    const std::unordered_map<Point<int>, char> &board, const Point<int> &pos)
{
  int rank = 0;

  for (const auto &offset : NeighborDiffs<int>())
  {
    const Point<int> neighbor = {pos.x + offset.x, pos.y + offset.y};

    if (!board.contains(neighbor) || board.at(neighbor) != '.')
      rank--;
  }

  return rank + GetCandidateTiles(board, pos).length();
}

std::generator<Point<int>> ConnectedTiles(const char tile)
{
  switch (tile)
  {
    case 'F':
      co_yield {1, 0};
      co_yield {0, 1};
      break;

    case '7':
      co_yield {-1, 0};
      co_yield {0, 1};
      break;

    case 'L':
      co_yield {0, -1};
      co_yield {1, 0};
      break;

    case 'J':
      co_yield {-1, 0};
      co_yield {0, -1};
      break;

    case '-':
      co_yield {1, 0};
      co_yield {-1, 0};
      break;

    case '|':
      co_yield {0, 1};
      co_yield {0, -1};
      break;
  }
}

bool HasLoopNotReachingAllTiles(
    const std::unordered_map<Point<int>, char> &board)
{
  using namespace std::literals::string_literals;

  std::unordered_map<Point<int>, bool> trace_components =
      board |
      std::views::filter(
          [](const auto &e)
          {
            return "F7LJ-|"s.contains(e.second);
          }) |
      std::views::transform(
          [](const auto &e)
          {
            return std::pair<Point<int>, bool>{e.first, false};
          }) |
      std::ranges::to<std::unordered_map<Point<int>, bool>>();

  for (auto &e : trace_components)
  {
    auto &[start_point, start_visited] = e;

    if (start_visited)
      continue;

    std::stack<std::pair<Point<int>, Point<int>>> to_visit(
        {{start_point, start_point}});

    while (!to_visit.empty())
    {
      auto [cur, pred] = to_visit.top();
      to_visit.pop();

      if (trace_components.at(cur))
      {
        // There is a cycle. At this point, if there is any unvisited trace
        // component, then we have a loop not containing all tiles.
        return std::ranges::any_of(
            trace_components,
            [](const auto &e)
            {
              return !e.second;
            });
      }

      trace_components.at(cur) = true;

      for (const auto &offset : ConnectedTiles(board.at(cur)))
      {
        const Point<int> neighbor = {cur.x + offset.x, cur.y + offset.y};

        if (board.contains(neighbor) && neighbor != pred &&
            !"#."s.contains(board.at(neighbor)) &&
            !trace_components.at(neighbor))
          to_visit.push({neighbor, cur});
      }
    }
  }

  return false;
}

void RevertPlacements(
    std::stack<std::tuple<Point<int>, char, bool>> &guesses,
    std::unordered_set<Point<int>> &remaining)
{
  auto [pos, tile, processed] = guesses.top();

  while (!guesses.empty() && processed)
  {
    board.at(pos) = '.';
    remaining.insert(pos);
    guesses.pop();

    if (!guesses.empty())
      std::tie(pos, tile, processed) = guesses.top();
  }
}

bool FindSolution()
{
  std::stack<std::tuple<Point<int>, char, bool>> guesses;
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

  const auto first_pos = std::ranges::min(
      remaining,
      [](const auto &p1, const auto &p2)
      {
        return TileSelectionRank(board, p1) < TileSelectionRank(board, p2);
      });

  auto candidates = GetCandidateTiles(board, first_pos);

  for (const auto &candidate : candidates)
    guesses.push({first_pos, candidate, false});

  using std::chrono::high_resolution_clock;
  using namespace std::chrono_literals;
  auto t = high_resolution_clock::now();

  while (!guesses.empty())
  {
    auto &[pos, tile, processed] = guesses.top();
    board.at(pos) = tile;
    remaining.erase(pos);
    processed = true;

    if (high_resolution_clock::now() - t >= 1000ms)
    {
      std::print(std::cerr, "Remaining: {}    \r", remaining.size());
      t = high_resolution_clock::now();
    }

    if (HasLoopNotReachingAllTiles(board))
    {
      RevertPlacements(guesses, remaining);
      continue;
    }

    if (remaining.empty())
      return true;

    const auto next_pos = std::ranges::min(
        remaining,
        [](const auto &p1, const auto &p2)
        {
          return TileSelectionRank(board, p1) < TileSelectionRank(board, p2);
        });

    auto candidates = GetCandidateTiles(board, next_pos);

    if (candidates.empty())
    {
      RevertPlacements(guesses, remaining);
      continue;
    }

    for (const auto &candidate : candidates)
      guesses.push({next_pos, candidate, false});
  }

  return false;
}

std::size_t MissingTilesCount()
{
  std::size_t count = 0;

  for (const auto &tile : std::views::values(board))
    if (tile == '.')
      count++;

  return count;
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

  std::println("Number of missing tiles: {}", MissingTilesCount());
  DeduceTraces();
  std::println("Number of missing tiles: {}", MissingTilesCount());

  if (!FindSolution())
    std::println("\nNo solution");

  // debug
  //   std::println("");
  // PrintBoard();

  std::println("\n{}", GetBoardPrintTime());
}
