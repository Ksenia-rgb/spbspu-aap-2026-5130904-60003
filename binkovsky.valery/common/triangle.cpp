#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace binkovsky
{
  namespace
  {
    double crossProduct(const point_t & a, const point_t & b)
    {
      return a.x * b.y - a.y * b.x;
    }
  }

  Triangle::Triangle(const point_t & a, const point_t & b, const point_t & c):
    a_(a),
    b_(b),
    c_(c)
  {
    if (getArea() == 0.0)
    {
      throw std::invalid_argument("Triangle: degenerate triangle");
    }
  }

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0};
  }

  double Triangle::getArea() const
  {
    const point_t ab = {b_.x - a_.x, b_.y - a_.y};
    const point_t ac = {c_.x - a_.x, c_.y - a_.y};
    return std::abs(crossProduct(ab, ac)) / 2.0;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x});
    const double minY = std::min({a_.y, b_.y, c_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y});

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void Triangle::move(const point_t & point)
  {
    const point_t center = getCenter();
    move(point.x - center.x, point.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Triangle: scale coefficient must be positive");
    }

    const point_t center = getCenter();
    a_.x = center.x + (a_.x - center.x) * coefficient;
    a_.y = center.y + (a_.y - center.y) * coefficient;
    b_.x = center.x + (b_.x - center.x) * coefficient;
    b_.y = center.y + (b_.y - center.y) * coefficient;
    c_.x = center.x + (c_.x - center.x) * coefficient;
    c_.y = center.y + (c_.y - center.y) * coefficient;
  }

  Shape * Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
