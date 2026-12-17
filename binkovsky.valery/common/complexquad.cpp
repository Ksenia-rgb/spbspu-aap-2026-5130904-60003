#include "complexquad.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace binkovsky
{
  namespace
  {
    const double eps = 1e-10;

    double cross(const point_t & v, const point_t & w)
    {
      return v.x * w.y - v.y * w.x;
    }

    bool findIntersection(const point_t & p1, const point_t & p2,
                          const point_t & p3, const point_t & p4,
                          point_t & result)
    {
      const point_t r = {p2.x - p1.x, p2.y - p1.y};
      const point_t s = {p4.x - p3.x, p4.y - p3.y};
      const point_t qp = {p3.x - p1.x, p3.y - p1.y};

      const double denom = cross(r, s);
      if (std::abs(denom) < eps)
      {
        return false;
      }

      const double t = cross(qp, s) / denom;
      const double u = cross(qp, r) / denom;

      if (t <= 0.0 || t >= 1.0 || u <= 0.0 || u >= 1.0)
      {
        return false;
      }

      result = {p1.x + t * r.x, p1.y + t * r.y};
      return true;
    }

    double triangleArea(const point_t & a, const point_t & b, const point_t & c)
    {
      const point_t ab = {b.x - a.x, b.y - a.y};
      const point_t ac = {c.x - a.x, c.y - a.y};
      return std::abs(cross(ab, ac)) / 2.0;
    }
  }

  Complexquad::Complexquad(const point_t & a, const point_t & b,
                           const point_t & c, const point_t & d):
    a_(a),
    b_(b),
    c_(c),
    d_(d)
  {
    getIntersection();
  }

  point_t Complexquad::getIntersection() const
  {
    point_t inter = {0.0, 0.0};

    if (findIntersection(a_, b_, c_, d_, inter))
    {
      return inter;
    }
    if (findIntersection(b_, c_, d_, a_, inter))
    {
      return inter;
    }

    throw std::invalid_argument("Complexquad: sides do not intersect");
  }

  double Complexquad::getArea() const
  {
    point_t inter = {0.0, 0.0};

    if (findIntersection(a_, b_, c_, d_, inter))
    {
      return triangleArea(inter, b_, c_) + triangleArea(inter, d_, a_);
    }
    if (findIntersection(b_, c_, d_, a_, inter))
    {
      return triangleArea(inter, a_, b_) + triangleArea(inter, c_, d_);
    }

    throw std::invalid_argument("Complexquad: sides do not intersect");
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x, d_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x, d_.x});
    const double minY = std::min({a_.y, b_.y, c_.y, d_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y, d_.y});

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void Complexquad::move(const point_t & point)
  {
    const point_t center = getIntersection();
    move(point.x - center.x, point.y - center.y);
  }

  void Complexquad::move(double dx, double dy)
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

  void Complexquad::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Complexquad: scale coefficient must be positive");
    }

    const point_t center = getIntersection();

    a_.x = center.x + (a_.x - center.x) * coefficient;
    a_.y = center.y + (a_.y - center.y) * coefficient;
    b_.x = center.x + (b_.x - center.x) * coefficient;
    b_.y = center.y + (b_.y - center.y) * coefficient;
    c_.x = center.x + (c_.x - center.x) * coefficient;
    c_.y = center.y + (c_.y - center.y) * coefficient;
    d_.x = center.x + (d_.x - center.x) * coefficient;
    d_.y = center.y + (d_.y - center.y) * coefficient;
  }

  Shape * Complexquad::clone() const
  {
    return new Complexquad(*this);
  }
}
