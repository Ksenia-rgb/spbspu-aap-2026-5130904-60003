#ifndef SHAPE_OPERATIONS_HPP
#define SHAPE_OPERATIONS_HPP

#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace ovsyannikov
{
  struct scaling_t
  {
    point_t pivot;
    double factor;
  };

  class FrameBounds
  {
  public:
    explicit FrameBounds(const rectangle_t & frame);
    void include(const rectangle_t & frame);
    rectangle_t getFrameRect() const;

  private:
    double left_;
    double right_;
    double bottom_;
    double top_;
  };

  scaling_t readScaling(std::istream & input);
  void scaleFrom(Shape & shape, const point_t & pivot, double factor);
  void printShape(std::ostream & output, double area, const rectangle_t & frame);
  void printTotal(std::ostream & output, double area, const rectangle_t & frame);
}

#endif
