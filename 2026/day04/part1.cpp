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
  size_t total = 0;
  size_t line_count = 0;
  std::string barcode;

  while (!std::cin.eof())
  {
    std::getline(std::cin, barcode);

    if (barcode.empty())
    {
      break;
    }

    std::print("\rAnalysing barcode {}", line_count);

    bool found = false;
    for (size_t length = 1; !found; length++)
    {
      for (auto instructions : Candidates(
               std::string_view(barcode.begin(), barcode.begin() + length)))
      {
        // debug
        // std::println("{}", instructions_str);

        if (produces(instructions, barcode))
        {
          total += instructions.length();
          found = true;
          break;
        }
      }
    }

    line_count++;
  }

  std::println("\n{}", total);
}
