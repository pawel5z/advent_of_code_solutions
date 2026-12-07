#include <algorithm>
#include <generator>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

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

template <std::ranges::range R>
std::generator<std::vector<std::ranges::range_value_t<R>>> Product(
    R range, size_t repeat, std::vector<std::ranges::range_value_t<R>> acc)
{
  if (repeat == 0)
  {
    co_yield acc;
    co_return;
  }

  for (const auto &e : range)
  {
    auto sub_product = acc;
    sub_product.push_back(e);
    co_yield std::ranges::elements_of(Product(range, repeat - 1, sub_product));
  }
}

template <std::ranges::range R>
std::generator<std::vector<std::ranges::range_value_t<R>>> Product(
    const R range, size_t repeat)
{
  co_yield std::ranges::elements_of(Product(range, repeat, {}));
}

int main()
{
  const std::string colors = "roygbv";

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

    size_t length = 1;
    bool found = false;
    for (length = 0; !found; length++)
    {
      for (const auto &instructions : Product(barcode, length))
      {
        std::string instructions_str(instructions.begin(), instructions.end());
        instructions_str.push_back('\0');

        if (produces(instructions_str, barcode))
        {
          total += instructions_str.length();
          found = true;
          break;
        }
      }
    }

    line_count++;
  }

  std::println("\n{}", total);
}
