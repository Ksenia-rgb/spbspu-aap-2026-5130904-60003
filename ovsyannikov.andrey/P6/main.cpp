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
#include "composite-shape.hpp"

namespace ovsyannikov
{
  static void runDemo(CompositeShape & shapes);
  static void printShapes(std::ostream & out, const CompositeShape & shapes);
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
    ovsyannikov::CompositeShape shapes;
    shapes.append(std::make_unique< ovsyannikov::Ring >(ring_pos, inner_radius, outer_radius));
    shapes.preappend(std::make_unique< ovsyannikov::Rectangle >(rect_data));
    shapes.add(shapes.size(), std::make_unique< ovsyannikov::Diamond >(diamond_pos, horizontal, vertical));
    ovsyannikov::runDemo(shapes);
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

void ovsyannikov::runDemo(CompositeShape & shapes)
{
  std::cout << "Before scaling\n";
  printShapes(std::cout, shapes);

  const scaling_t scaling = readScaling(std::cin);
  shapes.scale(scaling.pivot, scaling.factor);
  std::cout << "After scaling\n";
  printShapes(std::cout, shapes);
}

void ovsyannikov::printShapes(std::ostream & out, const CompositeShape & shapes)
{
  for (std::size_t i = 0; i < shapes.size(); ++i)
  {
    const Shape & shape = shapes.get(i);
    const double area = shape.getArea();
    const rectangle_t frame = shape.getFrameRect();
    printShape(out, area, frame);
  }

  printTotal(out, shapes.getArea(), shapes.getFrameRect());
}
