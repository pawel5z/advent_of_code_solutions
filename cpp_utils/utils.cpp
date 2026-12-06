#include "utils.h"

#include <string>

bool IsWhitespace(const char &c)
{
  static const std::string wss(" \t\r\n");
  return wss.contains((c));
}
