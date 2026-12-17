#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include "base-types.hpp"
#include "shape.hpp"
#include <cstddef>

namespace venediktov {
class ComplexQuad : public Shape {
public:
  ComplexQuad(const point_t &a, const point_t &b, const point_t &c,
              const point_t &d);
  ~ComplexQuad() override = default;
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &new_pos) override;
  void move(double dx, double dy) override;
  void scale(double factor) override;
  Shape *clone() const override;

private:
  static constexpr size_t size = 4;
  point_t points_[size];
  point_t center_;
};
} // namespace venediktov

#endif
