#include <cassert>
#include <cmath>
#include <iostream>
#include <print>
#include <ranges>
#include <string>

#include "utils.h"

const std::size_t kStartOffset = 100000000000000;

char GetCharacterAtPos(const std::string &seed, std::size_t i)
{
  if (i < seed.length())
    return seed.at(i);

  i -= seed.length();
  float step_f = (1 + sqrt(1 + 8 * i)) / 2;
  assert(step_f >= 1);
  std::size_t step = floor(step_f);
  assert(step * (step - 1) / 2 <= i);
  // Index of the first character of step.
  std::size_t b = step * (step - 1) / 2;

  return GetCharacterAtPos(seed, step - 1 + step - (i - b) - 1);
}

int main()
{
  std::string line, seed;

  std::getline(std::cin, line);
  seed = *(Tokenize(line, ' ') | std::views::drop(1)).begin();

  std::size_t start, length;
  std::getline(std::cin, line);
  start = std::stoul(*(Tokenize(line, ' ') | std::views::drop(2)).begin()) - 1 +
          kStartOffset;
  std::getline(std::cin, line);
  length = std::stoul(*(Tokenize(line, ' ') | std::views::drop(2)).begin());

  // debug
  std::println(
      "seed: {}\nstart (0 based): {}\nlength: {}", seed, start, length);

  std::println(
      "{}", std::views::iota(start, start + length) |
                std::views::transform(
                    [&seed](const auto i)
                    {
                      return GetCharacterAtPos(seed, i);
                    }) |
                std::ranges::to<std::string>());
}
