#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

<<<<<<< HEAD
#include "base-types.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace bugaev {
const int bad_input_code = 1;
const int memory_error_code = 2;
const std::size_t shapes_count = 3;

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

static rectangle_t getTotalFrame(const Shape *const *shapes, std::size_t count)
{
const rectangle_t first = shapes[0]->getFrameRect();
double left = first.pos.x - (first.width * half);
double right = first.pos.x + (first.width * half);
double bottom = first.pos.y - (first.height * half);
double top = first.pos.y + (first.height * half);

for (std::size_t i = 0; i < count; ++i) {
  const rectangle_t frame = shapes[i]->getFrameRect();
  const double frame_left = frame.pos.x - (frame.width * half);
  const double frame_right = frame.pos.x + (frame.width * half);
  const double frame_bottom = frame.pos.y - (frame.height * half);
  const double frame_top = frame.pos.y + (frame.height * half);

  left = (frame_left < left) ? frame_left : left;
  right = (frame_right > right) ? frame_right : right;
  bottom = (frame_bottom < bottom) ? frame_bottom : bottom;
  top = (frame_top > top) ? frame_top : top;
}
return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};}

static void printShapes(const Shape *const *shapes, std::size_t count)
{
double total_area = 0.0;
for (std::size_t i = 0; i < count; ++i) {
const double area = shapes[i]->getArea();
total_area += area;
std::cout << "Shape [" << i << "]: area " << area << ", frame: ";
printFrame(shapes[i]->getFrameRect());
}
std::cout << "Total area: " << total_area << '\n';
std::cout << "Total frame: ";
printFrame(getTotalFrame(shapes, count));
}

static void scaleAll(Shape **shapes, std::size_t count, const point_t &center, double factor)
{
for (std::size_t i = 0; i < count; ++i) {
const point_t before = shapes[i]->getFrameRect().pos;
shapes[i]->move(center);
const point_t after = shapes[i]->getFrameRect().pos;
shapes[i]->scale(factor);
shapes[i]->move(factor * (before.x - after.x), factor * (before.y - after.y));
}
}

static void deleteShapes(Shape **shapes, std::size_t count)
{
for (std::size_t i = 0; i < count; ++i) {
delete shapes[i];
}
}
=======
#include "base-types.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace bugaev {
  const int bad_input_code = 1;
  const int memory_error_code = 2;
  const std::size_t shapes_count = 3;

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

  static rectangle_t getTotalFrame(const Shape *const *shapes, std::size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - (first.width * half);
    double right = first.pos.x + (first.width * half);
    double bottom = first.pos.y - (first.height * half);
    double top = first.pos.y + (first.height * half);
    for (std::size_t i = 0; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double frame_left = frame.pos.x - (frame.width * half);
      const double frame_right = frame.pos.x + (frame.width * half);
      const double frame_bottom = frame.pos.y - (frame.height * half);
      const double frame_top = frame.pos.y + (frame.height * half);
      left = (frame_left < left) ? frame_left : left;
      right = (frame_right > right) ? frame_right : right;
      bottom = (frame_bottom < bottom) ? frame_bottom : bottom;
      top = (frame_top > top) ? frame_top : top;
    }
    return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
  }

  static void printShapes(const Shape *const *shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total_area += area;
      std::cout << "Shape [" << i << "]: area " << area << ", frame: ";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << total_area << '\n';
    std::cout << "Total frame: ";
    printFrame(getTotalFrame(shapes, count));
  }

  static void scaleAll(Shape **shapes, std::size_t count, const point_t &center, double factor)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const point_t before = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      const point_t after = shapes[i]->getFrameRect().pos;
      shapes[i]->scale(factor);
      shapes[i]->move(factor * (before.x - after.x), factor * (before.y - after.y));
    }
  }

  static void deleteShapes(Shape **shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
  }
>>>>>>> 20024bc (P5:initial commit)
}

int main()
{
<<<<<<< HEAD
bugaev::Shape *shapes[bugaev::shapes_count] = {};
try {
shapes[0] = new bugaev::Rectangle(bugaev::rect_center, bugaev::rect_width, bugaev::rect_height);
shapes[1] = new bugaev::Ring(bugaev::ring_center, bugaev::ring_outer_radius, bugaev::ring_inner_radius);
shapes[2] = new bugaev::Concave(bugaev::concave_a, bugaev::concave_b, bugaev::concave_c, bugaev::concave_d);
} catch (const std::bad_alloc &) {
std::cerr << "Error: not enough memory\n";
bugaev::deleteShapes(shapes, bugaev::shapes_count);
return bugaev::memory_error_code;
} catch (const std::invalid_argument &error) {
std::cerr << "Error: " << error.what() << '\n';
bugaev::deleteShapes(shapes, bugaev::shapes_count);
return bugaev::bad_input_code;
}

std::cout << "Before scaling:\n";
bugaev::printShapes(shapes, bugaev::shapes_count);

std::cout << "Enter x y of scaling point and scale factor:\n";
bugaev::point_t center = {0.0, 0.0};
double factor = 0.0;

if (!(std::cin >> center.x >> center.y >> factor)) {
std::cerr << "Error: invalid input\n";
bugaev::deleteShapes(shapes, bugaev::shapes_count);
return bugaev::bad_input_code;
}

try {
bugaev::scaleAll(shapes, bugaev::shapes_count, center, factor);
} catch (const std::invalid_argument &error) {
std::cerr << "Error: " << error.what() << '\n';
bugaev::deleteShapes(shapes, bugaev::shapes_count);
return bugaev::bad_input_code;
}

std::cout << "After scaling:\n";
bugaev::printShapes(shapes, bugaev::shapes_count);
bugaev::deleteShapes(shapes, bugaev::shapes_count);
return 0;
}
=======
  bugaev::Shape *shapes[bugaev::shapes_count] = {};
  try {
    shapes[0] = new bugaev::Rectangle(bugaev::rect_center, bugaev::rect_width, bugaev::rect_height);
    shapes[1] = new bugaev::Ring(bugaev::ring_center, bugaev::ring_outer_radius, bugaev::ring_inner_radius);
    shapes[2] = new bugaev::Concave(bugaev::concave_a, bugaev::concave_b, bugaev::concave_c, bugaev::concave_d);
  } catch (const std::bad_alloc &) {
    std::cerr << "Error: not enough memory\n";
    bugaev::deleteShapes(shapes, bugaev::shapes_count);
    return bugaev::memory_error_code;
  } catch (const std::invalid_argument &error) {
    std::cerr << "Error: " << error.what() << '\n';
    bugaev::deleteShapes(shapes, bugaev::shapes_count);
    return bugaev::bad_input_code;
  }

  std::cout << "Before scaling:\n";
  bugaev::printShapes(shapes, bugaev::shapes_count);

  std::cout << "Enter x y of scaling point and scale factor:\n";
  bugaev::point_t center = {0.0, 0.0};
  double factor = 0.0;
  if (!(std::cin >> center.x >> center.y >> factor)) {
    std::cerr << "Error: invalid input\n";
    bugaev::deleteShapes(shapes, bugaev::shapes_count);
    return bugaev::bad_input_code;
  }

  try {
    bugaev::scaleAll(shapes, bugaev::shapes_count, center, factor);
  } catch (const std::invalid_argument &error) {
    std::cerr << "Error: " << error.what() << '\n';
    bugaev::deleteShapes(shapes, bugaev::shapes_count);
    return bugaev::bad_input_code;
  }

  std::cout << "After scaling:\n";
  bugaev::printShapes(shapes, bugaev::shapes_count);
  bugaev::deleteShapes(shapes, bugaev::shapes_count);
  return 0;
}
>>>>>>> 20024bc (P5:initial commit)
