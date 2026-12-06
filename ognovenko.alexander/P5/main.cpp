#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <stdexcept>

#include "rectangle.hpp"
#include "rubber.hpp"
#include "xquare.hpp"

namespace ognovenko
{
  using shape_ptr_t = std::unique_ptr<Shape>;

  static rectangle_t getOverallFrameRect(const shape_ptr_t shapes[], int count);
  static void printFrameRect(const rectangle_t& frame);
  static void printFigures(const shape_ptr_t shapes[], const char* const names[], int count);
  static void scaleAllFigures(const shape_ptr_t shapes[], point_t centers[], int count,
                              const point_t& pivot, double factor);
}

ognovenko::rectangle_t ognovenko::getOverallFrameRect(const ognovenko::shape_ptr_t shapes[], int count)
{
  constexpr double half = 0.5;
  const ognovenko::rectangle_t first = shapes[0]->getFrameRect();
  double left = first.pos.x - (first.width * half);
  double right = first.pos.x + (first.width * half);
  double bottom = first.pos.y - (first.height * half);
  double top = first.pos.y + (first.height * half);
  const bool invalid_horizontal_bounds = !std::isfinite(left) || !std::isfinite(right);
  const bool invalid_vertical_bounds = !std::isfinite(bottom) || !std::isfinite(top);
  if (invalid_horizontal_bounds || invalid_vertical_bounds)
  {
    throw std::invalid_argument("Frame rectangle is out of range");
  }

  for (int i = 1; i < count; ++i)
  {
    const ognovenko::rectangle_t frame = shapes[i]->getFrameRect();
    const double current_left = frame.pos.x - (frame.width * half);
    const double current_right = frame.pos.x + (frame.width * half);
    const double current_bottom = frame.pos.y - (frame.height * half);
    const double current_top = frame.pos.y + (frame.height * half);
    const bool invalid_horizontal_bounds = !std::isfinite(current_left)
        || !std::isfinite(current_right);
    const bool invalid_vertical_bounds = !std::isfinite(current_bottom)
        || !std::isfinite(current_top);
    if (invalid_horizontal_bounds || invalid_vertical_bounds)
    {
      throw std::invalid_argument("Frame rectangle is out of range");
    }
    if (current_left < left)
    {
      left = current_left;
    }
    if (current_right > right)
    {
      right = current_right;
    }
    if (current_bottom < bottom)
    {
      bottom = current_bottom;
    }
    if (current_top > top)
    {
      top = current_top;
    }
  }

  const double width = right - left;
  const double height = top - bottom;
  const ognovenko::point_t pos = {left + (width * half), bottom + (height * half)};
  const bool invalid_dimensions = !std::isfinite(width) || !std::isfinite(height);
  const bool invalid_position = !std::isfinite(pos.x) || !std::isfinite(pos.y);
  if (invalid_dimensions || invalid_position)
  {
    throw std::invalid_argument("Overall frame rectangle is out of range");
  }
  return {width, height, pos};
}

void ognovenko::printFrameRect(const ognovenko::rectangle_t& frame)
{
  std::cout << "  Frame rectangle: width = " << frame.width;
  std::cout << ", height = " << frame.height;
  std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
}

void ognovenko::printFigures(const ognovenko::shape_ptr_t shapes[], const char* const names[], int count)
{
  double total_area = 0.0;
  for (int i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    if (!std::isfinite(area))
    {
      throw std::invalid_argument("Figure area is out of range");
    }
    total_area += area;
    if (!std::isfinite(total_area))
    {
      throw std::invalid_argument("Total area is out of range");
    }
  }

  const ognovenko::rectangle_t overall_frame = ognovenko::getOverallFrameRect(shapes, count);
  for (int i = 0; i < count; ++i)
  {
    const ognovenko::rectangle_t frame = shapes[i]->getFrameRect();
    std::cout << names[i] << '\n';
    std::cout << "  Area: " << shapes[i]->getArea() << '\n';
    ognovenko::printFrameRect(frame);
  }

  std::cout << "Total area: " << total_area << '\n';
  std::cout << "Overall frame rectangle:\n";
  ognovenko::printFrameRect(overall_frame);
}

void ognovenko::scaleAllFigures(const ognovenko::shape_ptr_t shapes[],
                                ognovenko::point_t centers[], int count,
                                const ognovenko::point_t& pivot, double factor)
{
  for (int i = 0; i < count; ++i)
  {
    const double new_x = pivot.x + ((centers[i].x - pivot.x) * factor);
    const double new_y = pivot.y + ((centers[i].y - pivot.y) * factor);
    const ognovenko::point_t new_center = {new_x, new_y};
    if (!std::isfinite(new_center.x) || !std::isfinite(new_center.y))
    {
      throw std::invalid_argument("Scaled figure position is out of range");
    }
    shapes[i]->move(new_center);
    shapes[i]->scale(factor);
    centers[i] = new_center;
  }

  double total_area = 0.0;
  for (int i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    if (!std::isfinite(area))
    {
      throw std::invalid_argument("Scaled figure area is out of range");
    }
    total_area += area;
    if (!std::isfinite(total_area))
    {
      throw std::invalid_argument("Scaled total area is out of range");
    }
  }
  ognovenko::getOverallFrameRect(shapes, count);
}

int main()
{
  constexpr int invalid_input_exit_code = 1;
  constexpr int internal_error_exit_code = 2;
  constexpr int decimal_places = 2;
  const ognovenko::point_t rectangle_center = {-2.0, -1.0};
  const double rectangle_width = 4.0;
  const double rectangle_height = 2.0;
  const ognovenko::point_t xquare_center = {4.0, 1.0};
  const double xquare_diagonal = 3.0;
  const ognovenko::point_t rubber_outer_center = {8.0, 1.0};
  const double rubber_outer_radius = 5.0;
  const ognovenko::point_t rubber_inner_center = {9.0, 2.0};
  const double rubber_inner_radius = 1.5;

  try
  {
    const ognovenko::shape_ptr_t shapes[] = {
      std::make_unique<ognovenko::Rectangle>(
          rectangle_center, rectangle_width, rectangle_height),
      std::make_unique<ognovenko::Xquare>(xquare_center, xquare_diagonal),
      std::make_unique<ognovenko::Rubber>(rubber_outer_center, rubber_outer_radius,
          rubber_inner_center, rubber_inner_radius)
    };
    const char* const names[] = {"Rectangle", "Xquare", "Rubber"};
    ognovenko::point_t centers[] = {rectangle_center, xquare_center, rubber_inner_center};
    const int count = static_cast<int>(sizeof(shapes) / sizeof(shapes[0]));

    std::cout << std::fixed << std::setprecision(decimal_places);
    std::cout << "Before scaling:\n";
    ognovenko::printFigures(shapes, names, count);

    ognovenko::point_t pivot = {};
    double factor = 0.0;
    if (!(std::cin >> pivot.x >> pivot.y >> factor)
        || !std::isfinite(pivot.x)
        || !std::isfinite(pivot.y)
        || !std::isfinite(factor)
        || factor <= 0.0)
    {
      std::cerr << "Invalid input: expected a point and a positive scale factor\n";
      return invalid_input_exit_code;
    }

    ognovenko::scaleAllFigures(shapes, centers, count, pivot, factor);
    std::cout << "After scaling:\n";
    ognovenko::printFigures(shapes, names, count);
  }
  catch (const std::invalid_argument& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return invalid_input_exit_code;
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return internal_error_exit_code;
  }

  return 0;
}
