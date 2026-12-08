#include "composite-shape.hpp"

#include "concave.hpp"
#include "rectangle.hpp"
#include "ring.hpp"

#include <iostream>
#include <new>
#include <stdexcept>

namespace bugaev
{
  const int bad_input_code = 1;
  const int memory_error_code = 2;

  const point_t rect_center = {1.0, 1.0};
  const double rect_width = 4.0;
  const double rect_height = 2.0;

  const point_t ring_center = {0.0, 0.0};
  const double ring_outer_radius = 5.0;
  const double ring_inner_radius = 2.0;

  const point_t concave_a = {0.0, 0.0};
  const point_t concave_b = {6.0, 0.0};
  const point_t concave_c = {3.0, 6.0};
  const point_t concave_d = {3.0, 2.0};

  static void printFrame(const rectangle_t &frame)
  {
    std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
    std::cout << "width " << frame.width << ", height " << frame.height << '\n';
  }

  static rectangle_t getTotalFrame(const CompositeShape &shapes)
  {
    if (shapes.empty())
    {
      throw std::invalid_argument("composite shape is empty");
    }

    const rectangle_t first = shapes.at(0).getFrameRect();
    double left = first.pos.x - (first.width * half);
    double right = first.pos.x + (first.width * half);
    double bottom = first.pos.y - (first.height * half);
    double top = first.pos.y + (first.height * half);

    for (std::size_t i = 1; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();

      if (frame.pos.x - (frame.width * half) < left)
      {
        left = frame.pos.x - (frame.width * half);
      }
      if (frame.pos.x + (frame.width * half) > right)
      {
        right = frame.pos.x + (frame.width * half);
      }
      if (frame.pos.y - (frame.height * half) < bottom)
      {
        bottom = frame.pos.y - (frame.height * half);
      }
      if (frame.pos.y + (frame.height * half) > top)
      {
        top = frame.pos.y + (frame.height * half);
      }
    }

    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  static void printShapes(const CompositeShape &shapes)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.at(i).getArea();
      total_area += area;
      std::cout << "Shape [" << i << "]: area " << area << ", frame: ";
      printFrame(shapes.at(i).getFrameRect());
    }

    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes));
  }

  static void scaleAll(CompositeShape &shapes, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);
      const point_t before = shape.getFrameRect().pos;
      shape.move(center);
      const point_t after = shape.getFrameRect().pos;
      shape.scale(factor);
      shape.move(factor * (before.x - after.x), factor * (before.y - after.y));
    }
  }
}

int main()
{
  bugaev::CompositeShape shapes;
  int code = 0;

  try
  {
    bugaev::Rectangle rectangle(
        bugaev::rect_center, bugaev::rect_width, bugaev::rect_height);
    bugaev::Ring ring(
        bugaev::ring_center, bugaev::ring_outer_radius, bugaev::ring_inner_radius);
    bugaev::Concave concave(
        bugaev::concave_a, bugaev::concave_b, bugaev::concave_c, bugaev::concave_d);

    shapes.append(rectangle);
    shapes.append(ring);
    shapes.append(concave);

    std::cout << "Before scaling:\n";
    bugaev::printShapes(shapes);

    std::cout << "Enter x y of scaling point and scale factor:\n";
    bugaev::point_t center = {0.0, 0.0};
    double factor = 0.0;

    if (!(std::cin >> center.x >> center.y >> factor))
    {
      throw std::invalid_argument("invalid input");
    }

    bugaev::scaleAll(shapes, center, factor);

    std::cout << "After scaling:\n";
    bugaev::printShapes(shapes);
  }
  catch (const std::bad_alloc &)
  {
    std::cerr << "Error: not enough memory\n";
    code = bugaev::memory_error_code;
  }
  catch (const std::invalid_argument &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    code = bugaev::bad_input_code;
  }
  catch (const std::out_of_range &error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    code = bugaev::bad_input_code;
  }

  return code;
}
