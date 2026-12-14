#include <cstddef>
#include <exception>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include "../common/shape-operations.hpp"

namespace ovsyannikov
{
  static void runDemo(Shape * const * shapes, std::size_t count);
  static void scaleShapes(Shape * const * shapes, std::size_t count, const point_t & pivot, double factor);
  static void printShapes(std::ostream & out, const Shape * const * shapes, std::size_t count);
  static void deleteShapes(Shape * const * shapes, std::size_t count) noexcept;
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
    ovsyannikov::Shape ** const shapes = new ovsyannikov::Shape *[count]{};
    try
    {
      shapes[0] = new ovsyannikov::Rectangle(rect_data);
      shapes[1] = new ovsyannikov::Ring(ring_pos, inner_radius, outer_radius);
      shapes[diamond_index] = new ovsyannikov::Diamond(diamond_pos, horizontal, vertical);
      ovsyannikov::runDemo(shapes, count);
    }
    catch (...)
    {
      ovsyannikov::deleteShapes(shapes, count);
      throw;
    }
    ovsyannikov::deleteShapes(shapes, count);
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

void ovsyannikov::runDemo(Shape * const * const shapes, std::size_t count)
{
  std::cout << "Before scaling\n";
  printShapes(std::cout, shapes, count);

  const scaling_t scaling = readScaling(std::cin);
  scaleShapes(shapes, count, scaling.pivot, scaling.factor);
  std::cout << "After scaling\n";
  printShapes(std::cout, shapes, count);
}

void ovsyannikov::scaleShapes(Shape * const * const shapes, std::size_t count, const point_t & pivot, double factor)
{
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleFrom(*shapes[i], pivot, factor);
  }
}

void ovsyannikov::printShapes(std::ostream & out, const Shape * const * const shapes, std::size_t count)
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

void ovsyannikov::deleteShapes(Shape * const * const shapes, std::size_t count) noexcept
{
  for (std::size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  delete[] shapes;
}
