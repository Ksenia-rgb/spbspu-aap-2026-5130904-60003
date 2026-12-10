#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/bubble.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include "../common/xquare.hpp"

namespace erarslan {
  const std::size_t SHAPES_COUNT = 3;
  const double RECTANGLE_WIDTH = 4.0;
  const double RECTANGLE_HEIGHT = 2.0;
  const double XQUARE_X = 5.0;
  const double XQUARE_Y = -1.0;
  const double XQUARE_SIDE = 2.0;
  const double BUBBLE_X = -3.0;
  const double BUBBLE_Y = 4.0;
  const double BUBBLE_RADIUS = 2.0;
  const double BUBBLE_ANCHOR_X = -2.0;
  const double BUBBLE_ANCHOR_Y = 4.5;

  void printShapes(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;
    rectangle_t total_frame = shapes[0]->getFrameRect();
    for (std::size_t i = 0; i < count; ++i) {
      printShapeInfo(std::cout, i + 1, *shapes[i]);
      total_area += shapes[i]->getArea();
      total_frame = mergeFrames(total_frame, shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Total frame: ";
    printFrame(std::cout, total_frame);
  }

  void scaleShapes(Shape* const* shapes, std::size_t count, const point_t& point, double coefficient)
  {
    for (std::size_t i = 0; i < count; ++i) {
      scaleShape(*shapes[i], point, coefficient);
    }
  }

  void deleteShapes(Shape* const* shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
  }
}

int main()
{
  using namespace erarslan;
  Shape* shapes[SHAPES_COUNT] = {nullptr, nullptr, nullptr};
  try {
    shapes[0] = new Rectangle(point_t{0.0, 0.0}, RECTANGLE_WIDTH, RECTANGLE_HEIGHT);
    shapes[1] = new Xquare(point_t{XQUARE_X, XQUARE_Y}, XQUARE_SIDE);
    shapes[2] = new Bubble(point_t{BUBBLE_X, BUBBLE_Y}, BUBBLE_RADIUS, point_t{BUBBLE_ANCHOR_X, BUBBLE_ANCHOR_Y});
  } catch (const std::exception& error) {
    deleteShapes(shapes, SHAPES_COUNT);
    std::cerr << "Error: " << error.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  printShapes(shapes, SHAPES_COUNT);

  point_t point{0.0, 0.0};
  double coefficient = 0.0;
  if (!(std::cin >> point.x >> point.y >> coefficient) || coefficient <= 0.0) {
    deleteShapes(shapes, SHAPES_COUNT);
    std::cerr << "Error: invalid scaling parameters\n";
    return 1;
  }

  scaleShapes(shapes, SHAPES_COUNT, point, coefficient);
  std::cout << "After scaling:\n";
  printShapes(shapes, SHAPES_COUNT);
  deleteShapes(shapes, SHAPES_COUNT);
  return 0;
}
