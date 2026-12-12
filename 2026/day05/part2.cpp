#include <algorithm>
#include <cmath>
#include <functional>
#include <generator>
#include <iostream>
#include <print>
#include <ranges>
#include <regex>
#include <unordered_set>

using Operation = std::function<uint(uint)>;

std::generator<uint> ReachableNumbers(
    const std::vector<Operation> &operations,
    uint acc,
    std::unordered_set<uint> &reached)
{
  // std::println("{}", acc);

  if (acc > 9999 || reached.contains(acc))
  {
    co_return;
  }

  reached.insert(acc);
  co_yield acc;

  for (const auto &op : operations)
  {
    co_yield std::ranges::elements_of(
        ReachableNumbers(operations, op(acc), reached));
  }
}

std::generator<uint> ReachableNumbers(
    const std::vector<Operation> &operations, uint acc = 0)
{
  std::unordered_set<uint> reached;
  co_yield std::ranges::elements_of(ReachableNumbers(operations, acc, reached));
}

std::generator<std::string> Tokenize(std::string_view string, char delimiter)
{
  auto begin = string.begin();
  while (begin < string.end())
  {
    auto delimiter_pos =
        string.find(delimiter, std::distance(string.begin(), begin));

    if (delimiter_pos == std::string::npos)
    {
      delimiter_pos = string.length();
    }

    co_yield std::string(begin, string.begin() + delimiter_pos);
    begin = string.begin() + delimiter_pos + 1;
  }
}

int main()
{
  std::string line;
  std::getline(std::cin, line);

  std::vector<Operation> operations;

  for (auto token : Tokenize(line, ' '))
  {
    token = token.substr(1, token.length() - 2);  // strip square brackets

    if (token == "bksp")
    {
      operations.emplace_back(
          [](const auto v)
          {
            return v / 10;
          });
    }
    else if (token == "oct")
    {
      operations.emplace_back(
          [](const auto v)
          {
            return std::stoul(std::format("{:o}", v));
          });
    }
    else if (token.at(0) == '*')
    {
      uint factor = std::stoul(std::string(token.begin() + 1, token.end()));
      operations.emplace_back(
          [=](const auto v)
          {
            return v * factor;
          });
    }
    else if (token.at(0) == '/')
    {
      uint divider = std::stoul(std::string(token.begin() + 1, token.end()));
      operations.emplace_back(
          [=](const auto v)
          {
            return v / divider;
          });
    }
    else if (
        auto arrow_begin_idx = token.find("->");
        arrow_begin_idx != std::string::npos)
    {
      std::regex a(token.begin(), token.begin() + arrow_begin_idx);
      std::string b(token.begin() + arrow_begin_idx + 2, token.end());
      operations.emplace_back(
          [=](const auto v)
          {
            auto v_str = std::format("{}", v);
            std::string result = std::regex_replace(v_str, a, b);
            return std::stoul(result);
          });
    }
    else if (std::regex_match(token, std::regex{R"([0-9]+)"}))
    {
      auto input = std::stoul(token);
      operations.emplace_back(
          [=](const auto v)
          {
            return v * (uint)std::pow(10, token.length()) + input;
          });
    }
  }

  std::println(
      "{}", std::ranges::fold_left(
                ReachableNumbers(operations) |
                    std::ranges::to<std::unordered_set<uint>>(),
                0, std::plus<uint>()));
}
