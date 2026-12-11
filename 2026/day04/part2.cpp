#include <algorithm>
#include <generator>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

static const std::string colors = "roygbv";

bool produces(const std::string &instructions, const std::string &barcode)
{
  return std::ranges::all_of(
      std::views::enumerate(barcode),
      [&](const auto &v)
      {
        auto &[i, color] = v;
        return color == '?' ||
               color == instructions.at(i % instructions.length());
      });
}

std::generator<std::string> Candidates(
    std::string_view barcode, size_t pos, std::string acc)
{
  if (pos == barcode.length())
  {
    co_yield acc;
    co_return;
  }

  if (barcode.at(pos) == '?')
  {
    for (const auto &c : colors)
    {
      co_yield std::ranges::elements_of(Candidates(barcode, pos + 1, acc + c));
    }
  }
  else
  {
    co_yield std::ranges::elements_of(
        Candidates(barcode, pos + 1, acc + barcode.at(pos)));
  }
}

std::generator<std::string> Candidates(std::string_view barcode)
{
  co_yield std::ranges::elements_of(Candidates(barcode, 0, std::string()));
}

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
    std::print("\rTrying instructions of length {}", length);

    for (auto instructions : Candidates(
             std::string_view(barcode.begin(), barcode.begin() + length)))
    {
      if (produces(instructions, barcode))
      {
        std::println("\n{}", length);
        found = true;
        break;
      }
    }
  }
}
