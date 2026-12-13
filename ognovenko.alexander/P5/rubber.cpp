#include "rubber.hpp"

#include <cmath>

#include "shape-validation.hpp"

namespace ognovenko
{
  namespace
  {
    constexpr long double pi = 3.141592653589793238462643383279502884L;
    constexpr double diameter_multiplier = 2.0;

    bool hasValidRubberGeometry(
        const point_t &outer_pos, double outer_radius, const point_t &inner_pos, double inner_radius)
    {
      const long double dx = static_cast< long double >(outer_pos.x) - inner_pos.x;
      const long double dy = static_cast< long double >(outer_pos.y) - inner_pos.y;
      const long double distance = std::hypot(dx, dy);
      const long double gap = static_cast< long double >(outer_radius) - inner_radius;
      return distance > 0.0L && gap > 0.0L && distance < gap;
    }

    double calculateArea(double outer_radius, double inner_radius)
    {
      const long double radius_difference = static_cast< long double >(outer_radius) - inner_radius;
      const long double radius_sum = static_cast< long double >(outer_radius) + inner_radius;
      const long double area = (pi * radius_difference) * radius_sum;
      if (!(area > 0.0L))
      {
        throw std::overflow_error("Rubber area is out of range");
      }
      return detail::checkedToDouble(area, "Rubber area is out of range");
    }

    Rubber::Rubber(const point_t &outer_pos, double outer_radius, const point_t &inner_pos, double inner_radius):
      Shape(inner_pos),
      outer_pos_(outer_pos),
      outer_radius_(outer_radius),
      inner_radius_(inner_radius)
    {
      detail::validatePositive(outer_radius_, "Rubber outer radius must be positive");
      detail::validatePositive(inner_radius_, "Rubber inner radius must be positive");
      if (!hasValidRubberGeometry(outer_pos_, outer_radius_, center_, inner_radius_))
      {
        throw std::invalid_argument("Rubber inner circle must be inside and not concentric");
      }
      detail::checkedPositiveProduct(diameter_multiplier, outer_radius_, "Rubber diameter is out of range");
      calculateArea(outer_radius_, inner_radius_);
    }

    double Rubber::getArea() const
    {
      return calculateArea(outer_radius_, inner_radius_);
    }

    rectangle_t Rubber::getFrameRect() const
    {
      const double diameter
          = detail::checkedPositiveProduct(diameter_multiplier, outer_radius_, "Rubber diameter is out of range");
      return {diameter, diameter, outer_pos_};
    }

    void Rubber::move(const point_t &pos)
    {
      const long double offset_x = static_cast< long double >(outer_pos_.x) - center_.x;
      const long double offset_y = static_cast< long double >(outer_pos_.y) - center_.y;
      const point_t new_outer_pos
          = {detail::checkedToDouble(static_cast< long double >(pos.x) + offset_x, "Rubber position is out of range"),
              detail::checkedToDouble(static_cast< long double >(pos.y) + offset_y, "Rubber position is out of range")};
      if (!hasValidRubberGeometry(new_outer_pos, outer_radius_, pos, inner_radius_))
      {
        throw std::overflow_error("Rubber geometry is out of range after movement");
      }
      outer_pos_ = new_outer_pos;
      center_ = pos;
    }

    void Rubber::move(double dx, double dy)
    {
      const point_t new_center = {detail::checkedAdd(center_.x, dx, "Rubber position is out of range"),
          detail::checkedAdd(center_.y, dy, "Rubber position is out of range")};
      const point_t new_outer_pos = {detail::checkedAdd(outer_pos_.x, dx, "Rubber position is out of range"),
          detail::checkedAdd(outer_pos_.y, dy, "Rubber position is out of range")};
      if (!hasValidRubberGeometry(new_outer_pos, outer_radius_, new_center, inner_radius_))
      {
        throw std::overflow_error("Rubber geometry is out of range after movement");
      }
      center_ = new_center;
      outer_pos_ = new_outer_pos;
    }

    void Rubber::scale(double factor)
    {
      detail::validatePositive(factor, "Scale factor must be positive");
      const long double offset_x = (static_cast< long double >(outer_pos_.x) - center_.x) * factor;
      const long double offset_y = (static_cast< long double >(outer_pos_.y) - center_.y) * factor;
      const point_t new_outer_pos = {detail::checkedToDouble(static_cast< long double >(center_.x) + offset_x,
                                         "Scaled Rubber position is out of range"),
          detail::checkedToDouble(
              static_cast< long double >(center_.y) + offset_y, "Scaled Rubber position is out of range")};
      const double new_outer_radius
          = detail::checkedPositiveProduct(outer_radius_, factor, "Scaled Rubber outer radius is out of range");
      const double new_inner_radius
          = detail::checkedPositiveProduct(inner_radius_, factor, "Scaled Rubber inner radius is out of range");
      detail::checkedPositiveProduct(diameter_multiplier, new_outer_radius, "Scaled Rubber diameter is out of range");
      calculateArea(new_outer_radius, new_inner_radius);
      if (!hasValidRubberGeometry(new_outer_pos, new_outer_radius, center_, new_inner_radius))
      {
        throw std::overflow_error("Scaled Rubber geometry is out of range");
      }
      outer_pos_ = new_outer_pos;
      outer_radius_ = new_outer_radius;
      inner_radius_ = new_inner_radius;
    }
