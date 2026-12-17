#ifndef SQUARE_HPP
#define SQUARE_HPP
#include "base-types.hpp"
#include "shape.hpp"

namespace venediktov
{
  class Square: public Shape
  {
  public:
    Square(const point_t &center, double length);
    ~Square() override = default;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &new_pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;
    Shape *clone() const override;

  private:
    point_t center_;
    double length_;
  };
}

#endif
