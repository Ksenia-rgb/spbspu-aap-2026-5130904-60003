#include "rectangle.hpp"
#include <stdexcept>

namespace binkovsky
{
  Rectangle::Rectangle(const point_t & center, double width, double height):
    center_(center),
    width_(width),
    height_(height)
  {
    if (width_ <= 0.0 || height_ <= 0.0)
    {
      throw std::invalid_argument("Rectangle: width and height must be positive");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t & point)
  {
    center_ = point;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Rectangle: scale coefficient must be positive");
    }
    width_ *= coefficient;
    height_ *= coefficient;
  }

  Shape * Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
