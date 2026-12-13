#include "utils.h"

#include <string>

bool IsWhitespace(const char &c)
{
  static const std::string wss(" \t\r\n");
  return wss.contains((c));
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
