<<<<<<< HEAD
#include "concave.hpp"
#include "base-types.hpp"
=======
#include "concave.hpp"

>>>>>>> 20024bc (P5:initial commit)
#include <cmath>
#include <stdexcept>

namespace bugaev {
  static double calcCrossProduct(const point_t &a, const point_t &b, const point_t &c)
  {
    return ((b.x - a.x) * (c.y - a.y)) - ((b.y - a.y) * (c.x - a.x));
  }

  static void scalePoint(point_t &point, const point_t &center, double factor)
  {
    point.x = center.x + ((point.x - center.x) * factor);
    point.y = center.y + ((point.y - center.y) * factor);
  }
<<<<<<< HEAD
=======

  static double getMin(double first, double second)
  {
    return (first < second) ? first : second;
  }

  static double getMax(double first, double second)
  {
    return (first > second) ? first : second;
  }
>>>>>>> 20024bc (P5:initial commit)
}

bugaev::Concave::Concave(const point_t &a, const point_t &b, const point_t &c, const point_t &d):
  a_(a),
  b_(b),
  c_(c),
  d_(d)
{
  const double ab = calcCrossProduct(a_, b_, d_);
  const double bc = calcCrossProduct(b_, c_, d_);
  const double ca = calcCrossProduct(c_, a_, d_);
<<<<<<< HEAD

  const bool is_positive = (ab > 0.0) && (bc > 0.0) && (ca > 0.0);
  const bool is_negative = (ab < 0.0) && (bc < 0.0) && (ca < 0.0);

=======
  const bool is_positive = (ab > 0.0) && (bc > 0.0) && (ca > 0.0);
  const bool is_negative = (ab < 0.0) && (bc < 0.0) && (ca < 0.0);
>>>>>>> 20024bc (P5:initial commit)
  if (!is_positive && !is_negative) {
    throw std::invalid_argument("point d must lie strictly inside triangle abc");
  }
}

double bugaev::Concave::getArea() const
{
  const double outer = std::abs(calcCrossProduct(a_, b_, c_));
  const double cut = std::abs(calcCrossProduct(a_, c_, d_));
  return (outer - cut) * half;
}

bugaev::rectangle_t bugaev::Concave::getFrameRect() const
{
<<<<<<< HEAD
  double left = a_.x;
  double right = a_.x;
  double bottom = a_.y;
  double top = a_.y;

  if (b_.x < left) left = b_.x;
  if (c_.x < left) left = c_.x;
  if (d_.x < left) left = d_.x;

  if (b_.x > right) right = b_.x;
  if (c_.x > right) right = c_.x;
  if (d_.x > right) right = d_.x;

  if (b_.y < bottom) bottom = b_.y;
  if (c_.y < bottom) bottom = c_.y;
  if (d_.y < bottom) bottom = d_.y;

  if (b_.y > top) top = b_.y;
  if (c_.y > top) top = c_.y;
  if (d_.y > top) top = d_.y;

  return {
    right - left,
    top - bottom,
    {(left + right) * half, (bottom + top) * half}
  };
=======
  const double left = getMin(getMin(a_.x, b_.x), getMin(c_.x, d_.x));
  const double right = getMax(getMax(a_.x, b_.x), getMax(c_.x, d_.x));
  const double bottom = getMin(getMin(a_.y, b_.y), getMin(c_.y, d_.y));
  const double top = getMax(getMax(a_.y, b_.y), getMax(c_.y, d_.y));
  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
>>>>>>> 20024bc (P5:initial commit)
}

void bugaev::Concave::move(const point_t &target)
{
  move(target.x - d_.x, target.y - d_.y);
}

void bugaev::Concave::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
  d_.x += dx;
  d_.y += dy;
}

void bugaev::Concave::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("scale factor must be positive");
  }
<<<<<<< HEAD

  scalePoint(a_, d_, factor);
  scalePoint(b_, d_, factor);
  scalePoint(c_, d_, factor);
}
=======
  scalePoint(a_, d_, factor);
  scalePoint(b_, d_, factor);
  scalePoint(c_, d_, factor);
}
>>>>>>> 20024bc (P5:initial commit)
