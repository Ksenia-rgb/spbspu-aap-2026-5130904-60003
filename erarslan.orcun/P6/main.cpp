#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"

namespace erarslan {
  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double SMALL_RECTANGLE_X = 7.0;
  const double SMALL_RECTANGLE_Y = 3.0;
  const double SMALL_RECTANGLE_SIDE = 1.0;
  const double XQUARE_X = 5.0;
  const double XQUARE_Y = -1.0;
  const double XQUARE_SIDE = 2.0;
  const double BUBBLE_X = -3.0;
  const double BUBBLE_Y = 4.0;
  const double BUBBLE_RADIUS = 2.0;
  const double BUBBLE_ANCHOR_X = -2.0;
  const double BUBBLE_ANCHOR_Y = 4.5;

  void printShapes(const CompositeShape& shapes)
  {
    double total_area = 0.0;
    rectangle_t total_frame = shapes.first().getFrameRect();
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      printShapeInfo(std::cout, i + 1, shapes.get(i));
      total_area += shapes.get(i).getArea();
      total_frame = mergeFrames(total_frame, shapes.get(i).getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrame(std::cout, total_frame);
  }

  void scaleShapes(CompositeShape& shapes, const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      scaleShape(shapes.get(i), point, coefficient);
    }
  }

  CompositeShape makeShapes()
  {
    CompositeShape shapes;
    shapes.append(Xquare(point_t{XQUARE_X, XQUARE_Y}, XQUARE_SIDE));
    shapes.append(Bubble(point_t{BUBBLE_X, BUBBLE_Y}, BUBBLE_RADIUS, point_t{BUBBLE_ANCHOR_X, BUBBLE_ANCHOR_Y}));
    shapes.preappend(Rectangle(point_t{0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT));
    const Rectangle extra(point_t{SMALL_RECTANGLE_X, SMALL_RECTANGLE_Y}, SMALL_RECTANGLE_SIDE, SMALL_RECTANGLE_SIDE);
    shapes.add(extra, 1);
    shapes.remove(1);
    return shapes;
  }
}

int main()
{
  using namespace erarslan;
  CompositeShape shapes;
  try {
    shapes = makeShapes();
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(shapes);

  point_t point{0.0, 0.0};
  double coefficient = 0.0;
  if (!(std::cin >> point.x >> point.y >> coefficient) || coefficient <= 0.0) {
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  try {
    const CompositeShape before(shapes);
    scaleShapes(shapes, point, coefficient);
    std::cout << "After scaling:\n";
    printShapes(shapes);
    std::cout << "Unchanged copy, first shape: ";
    printShapeInfo(std::cout, 1, before.at(0));
  } catch (const std::exception& error) {
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }
  return 0;
}
