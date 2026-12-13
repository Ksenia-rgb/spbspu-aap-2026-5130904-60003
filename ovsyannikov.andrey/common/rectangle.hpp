#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include <memory>
#include "base-types.hpp"
#include "shape.hpp"

namespace ovsyannikov
{
  class Rectangle: public Shape
  {
  public:
    explicit Rectangle(const rectangle_t & rect);
    std::unique_ptr< Shape > clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & pos) override;
    void move(double dx, double dy) override;

  protected:
    void scaleShape(double factor) override;

  private:
    rectangle_t rect_;
  };
}

#endif
