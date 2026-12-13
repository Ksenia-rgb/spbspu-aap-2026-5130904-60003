#include "rectangle.hpp"

#include "shape-validation.hpp"

namespace ognovenko
{
  Rectangle::Rectangle(const point_t& pos, double width, double height):
    Shape(pos),
    width_(width),
    height_(height)
  {
    detail::validatePositive(width_, "Rectangle width must be positive");
    detail::validatePositive(height_, "Rectangle height must be positive");
    detail::checkedPositiveProduct(width_, height_, "Rectangle area is out of range");
  }

  double Rectangle::getArea() const
  {
    return detail::checkedPositiveProduct(width_, height_, "Rectangle area is out of range");
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& pos)
  {
    center_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    const point_t new_center = {
      detail::checkedAdd(center_.x, dx, "Rectangle position is out of range"),
      detail::checkedAdd(center_.y, dy, "Rectangle position is out of range")
    };
    center_ = new_center;
  }

  void Rectangle::scale(double factor)
  {
    detail::validatePositive(factor, "Scale factor must be positive");
    const double new_width = detail::checkedPositiveProduct(
        width_, factor, "Scaled rectangle width is out of range");
    const double new_height = detail::checkedPositiveProduct(
        height_, factor, "Scaled rectangle height is out of range");
    detail::checkedPositiveProduct(
        new_width, new_height, "Scaled rectangle area is out of range");
    width_ = new_width;
    height_ = new_height;
  }
}
