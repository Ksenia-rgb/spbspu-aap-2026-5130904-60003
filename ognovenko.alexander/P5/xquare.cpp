#include "xquare.hpp"

#include "shape-validation.hpp"

namespace ognovenko
{
  Xquare::Xquare(const point_t& pos, double diagonal):
    Shape(pos),
    diagonal_(diagonal)
  {
    detail::validatePositive(diagonal_, "Xquare diagonal must be positive");
    detail::checkedPositiveProduct(
        diagonal_, diagonal_ / 2.0, "Xquare area is out of range");
  }

  double Xquare::getArea() const
  {
    return detail::checkedPositiveProduct(
        diagonal_, diagonal_ / 2.0, "Xquare area is out of range");
  }

  rectangle_t Xquare::getFrameRect() const
  {
    return {diagonal_, diagonal_, center_};
  }

  void Xquare::move(const point_t& pos)
  {
    center_ = pos;
  }

  void Xquare::move(double dx, double dy)
  {
    const point_t new_center = {
      detail::checkedAdd(center_.x, dx, "Xquare position is out of range"),
      detail::checkedAdd(center_.y, dy, "Xquare position is out of range")
    };
    center_ = new_center;
  }

  void Xquare::scale(double factor)
  {
    detail::validatePositive(factor, "Scale factor must be positive");
    const double new_diagonal = detail::checkedPositiveProduct(
        diagonal_, factor, "Scaled Xquare diagonal is out of range");
    detail::checkedPositiveProduct(
        new_diagonal, new_diagonal / 2.0, "Scaled Xquare area is out of range");
    diagonal_ = new_diagonal;
  }
}
