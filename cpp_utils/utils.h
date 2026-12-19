#pragma once

#include <format>
#include <functional>
#include <generator>

template <typename T>
struct Point
{
  T x;
  T y;

  bool operator==(const Point<T> &) const = default;
  Point<T> operator-() const;

  T ManhattanDistance(const Point<T> &) const;
};

template <typename T>
Point<T> Point<T>::operator-() const
{
  return Point<T>{-x, -y};
}

template <typename T>
T Point<T>::ManhattanDistance(const Point<T> &p) const
{
  return std::abs(this->x - p.x) + std::abs(this->y - p.y);
}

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

template <typename T>
struct std::formatter<Point<T>, char>
{
  template <class ParseContext>
  constexpr ParseContext::iterator parse(ParseContext &ctx)
  {
    return ctx.begin();
  }

  template <class FmtContext>
  FmtContext::iterator format(Point<T> p, FmtContext &ctx) const
  {
    return std::format_to(ctx.out(), "{},{}", p.x, p.y);
  }
};

template <typename T>
std::generator<Point<T>> NeighborDiffs(bool include_diagonal = false)
{
  Point<T> p{(T)1, (T)0};
  for (std::size_t i = 0; i < 4; i++)
  {
    co_yield p;
    p = {-p.y, p.x};  // rotation 90 deg ccw
  }

  if (!include_diagonal)
    co_return;

  p.y = (T)1;

  for (std::size_t i = 0; i < 4; i++)
  {
    co_yield p;
    p = {-p.y, p.x};
  }
}

bool IsWhitespace(const char &c);
std::generator<std::string> Tokenize(std::string_view string, char delimiter);
