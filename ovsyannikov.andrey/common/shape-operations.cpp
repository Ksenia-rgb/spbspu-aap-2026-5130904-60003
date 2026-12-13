#include <shape-operations.hpp>
#include <algorithm>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <base-types.hpp>
#include <shape.hpp>

namespace ovsyannikov
{
  namespace
  {
    constexpr double half = 0.5;
  }

  static void printFrame(std::ostream & output, const rectangle_t & frame);
}

ovsyannikov::FrameBounds::FrameBounds(const rectangle_t & frame):
  left_(frame.pos.x - frame.width * half),
  right_(frame.pos.x + frame.width * half),
  bottom_(frame.pos.y - frame.height * half),
  top_(frame.pos.y + frame.height * half)
{}

void ovsyannikov::FrameBounds::include(const rectangle_t & frame)
{
  left_ = std::min(left_, frame.pos.x - frame.width * half);
  right_ = std::max(right_, frame.pos.x + frame.width * half);
  bottom_ = std::min(bottom_, frame.pos.y - frame.height * half);
  top_ = std::max(top_, frame.pos.y + frame.height * half);
}

ovsyannikov::rectangle_t ovsyannikov::FrameBounds::getFrameRect() const
{
  return {right_ - left_, top_ - bottom_, {(left_ + right_) * half, (bottom_ + top_) * half}};
}

ovsyannikov::scaling_t ovsyannikov::readScaling(std::istream & input)
{
  scaling_t scaling{};
  if (!(input >> scaling.pivot.x >> scaling.pivot.y >> scaling.factor))
  {
    throw std::invalid_argument("Enter two coordinates and a positive scale factor");
  }
  return scaling;
}

void ovsyannikov::scaleFrom(Shape & shape, const point_t & pivot, double factor)
{
  const point_t center = shape.getFrameRect().pos;
  shape.scale(factor);
  const double dx = (center.x - pivot.x) * (factor - 1.0);
  const double dy = (center.y - pivot.y) * (factor - 1.0);
  shape.move(dx, dy);
}

void ovsyannikov::printShape(std::ostream & output, double area, const rectangle_t & frame)
{
  output << "Area: " << area << '\n';
  output << "Frame: ";
  printFrame(output, frame);
}

void ovsyannikov::printTotal(std::ostream & output, double area, const rectangle_t & frame)
{
  output << "Total area: " << area << '\n';
  output << "Total frame: ";
  printFrame(output, frame);
}

void ovsyannikov::printFrame(std::ostream & output, const rectangle_t & frame)
{
  output << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
}
