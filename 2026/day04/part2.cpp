#include <algorithm>
#include <generator>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

static const std::string colors = "roygbv";

int main()
{
  std::string barcode;
  std::string line;

  while (!std::cin.eof())
  {
    std::getline(std::cin, line);

    if (line.empty())
    {
      break;
    }

    barcode += line;
  }

  std::println("Barcode length: {}", barcode.length());

  bool found = false;

  for (size_t length = 1; !found; length++)
  {
    std::print("\rTrying length {}", length);

    std::vector<std::string> color_sets(length, colors);

    for (size_t i = 0; i < barcode.length(); i++)
    {
      color_sets.at(i % length) =
          color_sets.at(i % length) |
          std::views::filter(
              [&, barcode, i](const auto c)
              {
                return c == barcode.at(i) || barcode.at(i) == '?';
              }) |
          std::ranges::to<std::string>();
    }

    if (std::any_of(
            color_sets.begin(), color_sets.end(),
            [](const auto color_set)
            {
              return color_set.length() == 0;
            }))
    {
      continue;
    }

    std::println("\n{}", length);
    found = true;
  }
}
