#include "shape-utils.hpp"
#include <cstddef>
#include <ostream>

erarslan::rectangle_t erarslan::mergeFrames(const rectangle_t& first, const rectangle_t& second)
{
  const double first_left = first.pos.x - first.width / 2;
  const double first_right = first.pos.x + first.width / 2;
  const double first_bottom = first.pos.y - first.height / 2;
  const double first_top = first.pos.y + first.height / 2;
  const double second_left = second.pos.x - second.width / 2;
  const double second_right = second.pos.x + second.width / 2;
  const double second_bottom = second.pos.y - second.height / 2;
  const double second_top = second.pos.y + second.height / 2;

  const double left = first_left < second_left ? first_left : second_left;
  const double right = first_right > second_right ? first_right : second_right;
  const double bottom = first_bottom < second_bottom ? first_bottom : second_bottom;
  const double top = first_top > second_top ? first_top : second_top;

  const point_t center{(left + right) / 2, (bottom + top) / 2};
  return rectangle_t{right - left, top - bottom, center};
}

void erarslan::printFrame(std::ostream& out, const rectangle_t& frame)
{
  out << "width " << frame.width << ", height " << frame.height;
  out << ", center (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void erarslan::printShapeInfo(std::ostream& out, std::size_t number, const Shape& shape)
{
  out << "Shape " << number << ": area " << shape.getArea() << "; frame: ";
  printFrame(out, shape.getFrameRect());
}

void erarslan::scaleShape(Shape& shape, const point_t& point, double coefficient)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  const double dx = after.x - before.x;
  const double dy = after.y - before.y;
  shape.scale(coefficient);
  shape.move(-dx * coefficient, -dy * coefficient);
}
