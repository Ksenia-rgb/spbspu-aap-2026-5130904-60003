#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include "../common/shape-operations.hpp"

namespace ovsyannikov
{
  using ShapePtr = std::unique_ptr< Shape >;

  static void runDemo(const ShapePtr * shapes, std::size_t count);
  static void scaleShapes(const ShapePtr * shapes, std::size_t count, const point_t & pivot, double factor);
  static void printShapes(std::ostream & out, const ShapePtr * shapes, std::size_t count);
}

int main()
{
  try
  {
    const ovsyannikov::rectangle_t rect_data{4.0, 2.0, {-2.0, 1.0}};
    const ovsyannikov::point_t ring_pos{3.0, 0.0};
    const double inner_radius = 1.0;
    const double outer_radius = 3.0;
    const ovsyannikov::point_t diamond_pos{0.0, -4.0};
    const double horizontal = 6.0;
    const double vertical = 4.0;
    const std::size_t count = 3;
    const std::size_t diamond_index = 2;
    const auto shapes = std::make_unique< ovsyannikov::ShapePtr[] >(count);
    shapes[0] = std::make_unique< ovsyannikov::Rectangle >(rect_data);
    shapes[1] = std::make_unique< ovsyannikov::Ring >(ring_pos, inner_radius, outer_radius);
    shapes[diamond_index] = std::make_unique< ovsyannikov::Diamond >(diamond_pos, horizontal, vertical);
    ovsyannikov::runDemo(shapes.get(), count);
  }
  catch (const std::invalid_argument & error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
  catch (const std::exception & error)
  {
    const int runtime_error = 2;
    std::cerr << error.what() << '\n';
    return runtime_error;
  }
  return 0;
}

void ovsyannikov::runDemo(const ShapePtr * const shapes, std::size_t count)
{
  std::cout << "Before scaling\n";
  printShapes(std::cout, shapes, count);

  const scaling_t scaling = readScaling(std::cin);
  scaleShapes(shapes, count, scaling.pivot, scaling.factor);
  std::cout << "After scaling\n";
  printShapes(std::cout, shapes, count);
}

void ovsyannikov::scaleShapes(const ShapePtr * const shapes, std::size_t count, const point_t & pivot, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleFrom(*shapes[i], pivot, factor);
  }
}

void ovsyannikov::printShapes(std::ostream & out, const ShapePtr * const shapes, std::size_t count)
{
  FrameBounds bounds(shapes[0]->getFrameRect());
  double total_area = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();
    printShape(out, area, frame);
    total_area += area;
    bounds.include(frame);
  }

  printTotal(out, total_area, bounds.getFrameRect());
}
