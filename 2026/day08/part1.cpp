#include <iostream>
#include <print>
#include <ranges>
#include <string>

#include "utils.h"

int main()
{
  std::string line, seed;

  std::getline(std::cin, line);
  seed = *(Tokenize(line, ' ') | std::views::drop(1)).begin();

  std::size_t start, length;
  std::getline(std::cin, line);
  start = std::stoul(*(Tokenize(line, ' ') | std::views::drop(2)).begin()) - 1;
  std::getline(std::cin, line);
  length = std::stoul(*(Tokenize(line, ' ') | std::views::drop(2)).begin());

  // debug
  std::println(
      "seed: {}\nstart (0 based): {}\nlength: {}", seed, start, length);

  std::string pass = seed;

  for (std::size_t step = 1; pass.length() < start + length; step++)
  {
    pass += std::string(pass.begin() + step - 1, pass.begin() + 2 * step - 1) |
            std::views::reverse | std::ranges::to<std::string>();
  }

  std::println(
      "{}",
      std::string_view(pass.begin() + start, pass.begin() + start + length));
}
