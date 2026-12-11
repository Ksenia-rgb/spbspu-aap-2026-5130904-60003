#include "composite-shape.hpp"
#include "../common/ellipse.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"

#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace manhica
{
  namespace
  {
    constexpr double TWO = 2.0;

    constexpr double RECTANGLE_ONE_WIDTH = 4.0;
    constexpr double RECTANGLE_ONE_HEIGHT = 2.0;

    constexpr double RECTANGLE_TWO_WIDTH = 3.0;
    constexpr double RECTANGLE_TWO_HEIGHT = 5.0;
    constexpr double RECTANGLE_TWO_X = 7.0;
    constexpr double RECTANGLE_TWO_Y = 2.0;

    constexpr double TRIANGLE_LEFT_X = -2.0;
    constexpr double TRIANGLE_RIGHT_X = 2.0;
    constexpr double TRIANGLE_TOP_Y = 4.0;

    constexpr double ELLIPSE_CENTER_X = 5.0;
    constexpr double ELLIPSE_CENTER_Y = 5.0;
    constexpr double ELLIPSE_RADIUS_X = 3.0;
    constexpr double ELLIPSE_RADIUS_Y = 2.0;
  }

  void scaleShapes(CompositeShape &shapes, const point_t &point, double factor)
  {
    if (!std::isfinite(factor) || factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);

      const point_t old_frame_center = shape.getFrameRect().pos;

      shape.move(point);

      const point_t moved_frame_center = shape.getFrameRect().pos;

      const double dx = factor * (old_frame_center.x - moved_frame_center.x);
      const double dy = factor * (old_frame_center.y - moved_frame_center.y);

      shape.scale(factor);
      shape.move(dx, dy);
    }
  }

  rectangle_t getOverallFrameRect(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("There must be at least one shape");
    }

    const rectangle_t first_frame = shapes.at(0).getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width / TWO;
    double max_x = first_frame.pos.x + first_frame.width / TWO;
    double min_y = first_frame.pos.y - first_frame.height / TWO;
    double max_y = first_frame.pos.y + first_frame.height / TWO;

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / TWO;
      const double right = frame.pos.x + frame.width / TWO;
      const double bottom = frame.pos.y - frame.height / TWO;
      const double top = frame.pos.y + frame.height / TWO;

      if (left < min_x)
      {
        min_x = left;
      }

      if (right > max_x)
      {
        max_x = right;
      }

      if (bottom < min_y)
      {
        min_y = bottom;
      }

      if (top > max_y)
      {
        max_y = top;
      }
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / TWO, (min_y + max_y) / TWO}};
  }

  void printShapes(const CompositeShape &shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const Shape &shape = shapes.at(i);
      const rectangle_t frame = shape.getFrameRect();
      const double area = shape.getArea();

      total_area += area;

      std::cout << "Shape " << i + 1 << ":\n";
      std::cout << "  Area: " << area << '\n';
      std::cout << "  Frame rectangle:\n";
      std::cout << "    Width: " << frame.width << '\n';
      std::cout << "    Height: " << frame.height << '\n';
      std::cout << "    Center: (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }

    const rectangle_t overall = getOverallFrameRect(shapes);

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Overall frame rectangle:\n";
    std::cout << "  Width: " << overall.width << '\n';
    std::cout << "  Height: " << overall.height << '\n';
    std::cout << "  Center: (" << overall.pos.x << ", " << overall.pos.y << ")\n";
  }
}

int main()
{
  using namespace manhica;

  CompositeShape shapes;

  try
  {
    const Rectangle rectangle_one(RECTANGLE_ONE_WIDTH, RECTANGLE_ONE_HEIGHT, {0.0, 0.0});

    const Rectangle rectangle_two(RECTANGLE_TWO_WIDTH, RECTANGLE_TWO_HEIGHT, {RECTANGLE_TWO_X, RECTANGLE_TWO_Y});

    const Triangle triangle({TRIANGLE_LEFT_X, 0.0}, {0.0, TRIANGLE_TOP_Y}, {TRIANGLE_RIGHT_X, 0.0});

    const Ellipse ellipse({ELLIPSE_CENTER_X, ELLIPSE_CENTER_Y}, ELLIPSE_RADIUS_X, ELLIPSE_RADIUS_Y);

    shapes.append(rectangle_one);
    shapes.append(rectangle_two);
    shapes.append(triangle);
    shapes.append(ellipse);

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "=== BEFORE SCALING ===\n";
    printShapes(shapes);

    point_t scaling_point = {};
    double scaling_factor = 0.0;

    std::cout << "\nEnter scaling point coordinates (x y): ";

    if (!(std::cin >> scaling_point.x >> scaling_point.y) || !std::isfinite(scaling_point.x)
        || !std::isfinite(scaling_point.y))
    {
      throw std::invalid_argument("Invalid point coordinates");
    }

    std::cout << "Enter scaling factor: ";

    if (!(std::cin >> scaling_factor) || !std::isfinite(scaling_factor) || scaling_factor <= 0.0)
    {
      throw std::invalid_argument("Scale factor must be positive and finite");
    }

    scaleShapes(shapes, scaling_point, scaling_factor);

    std::cout << "\n=== AFTER SCALING ===\n";
    printShapes(shapes);
  }
  catch (const std::exception &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return 1;
  }

  return 0;
}
