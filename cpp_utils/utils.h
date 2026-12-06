#include <functional>

template <typename T>
struct Point
{
  T x;
  T y;

  bool operator==(const Point<T> &) const = default;
};

template <typename T>
struct std::hash<Point<T>>
{
  size_t operator()(const Point<T> &p) const noexcept
  {
    auto hx = std::hash<T>{}(p.x);
    auto hy = std::hash<T>{}(p.y);
    return std::hash<size_t>{}(hx * hy);
  }
};

bool IsWhitespace(const char &c);
