#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "base-types.hpp"

namespace ognovenko
{
  class Shape
  {
  public:
    virtual ~Shape() = default;

    point_t getCenter() const
    {
      return center_;
    }

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double factor) = 0;

  protected:
    explicit Shape(const point_t& center):
      center_(center)
    {}

    point_t center_;
  };
}

#endif
