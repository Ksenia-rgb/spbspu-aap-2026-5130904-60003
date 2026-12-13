#include <rectangle.hpp>
#include <memory>
#include <stdexcept>
#include <base-types.hpp>
#include <shape.hpp>

ovsyannikov::Rectangle::Rectangle(const rectangle_t & rect):
  rect_(rect)
{
  if ((rect_.width <= 0.0) || (rect_.height <= 0.0))
  {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

std::unique_ptr< ovsyannikov::Shape > ovsyannikov::Rectangle::clone() const
{
  return std::make_unique< Rectangle >(*this);
}

double ovsyannikov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

ovsyannikov::rectangle_t ovsyannikov::Rectangle::getFrameRect() const
{
  return rect_;
}

void ovsyannikov::Rectangle::move(const point_t & pos)
{
  rect_.pos = pos;
}

void ovsyannikov::Rectangle::move(double dx, double dy)
{
  move({rect_.pos.x + dx, rect_.pos.y + dy});
}

void ovsyannikov::Rectangle::scaleShape(double factor)
{
  rect_.width *= factor;
  rect_.height *= factor;
}
