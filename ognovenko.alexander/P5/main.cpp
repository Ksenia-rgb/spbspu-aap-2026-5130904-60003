#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "rubber.hpp"
#include "shape-validation.hpp"
#include "shape.hpp"
#include "xquare.hpp"

namespace ognovenko
{
  struct figures_info_t
  {
    double total_area;
    rectangle_t overall_frame;
  };

  static void validateShapes(Shape *const shapes[], int count);
  static double getTotalArea(Shape *const shapes[], int count);
  static rectangle_t getOverallFrameRect(Shape *const shapes[], int count);
  static figures_info_t getFiguresInfo(Shape *const shapes[], int count);
  static void printFrameRect(const rectangle_t &frame);
  static void printFigures(Shape *const shapes[], const char *const names[], int count, const figures_info_t &info);
  static figures_info_t scaleAllFigures(Shape *const shapes[], int count, const point_t &pivot, double factor);
  static void deleteFigures(Shape *shapes[], int count) noexcept;

  void ognovenko::validateShapes(ognovenko::Shape *const shapes[], int count)
  {
    if (shapes == nullptr || count <= 0)
    {
      throw std::invalid_argument("At least one figure is required");
    }
    for (int i = 0; i < count; ++i)
    {
      if (shapes[i] == nullptr)
      {
        throw std::invalid_argument("Figure pointer must not be null");
      }
    }
  }

  double ognovenko::getTotalArea(ognovenko::Shape *const shapes[], int count)
  {
    ognovenko::validateShapes(shapes, count);
    double total_area = 0.0;
    for (int i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      if (!(area > 0.0))
      {
        throw std::overflow_error("Figure area is out of range");
      }
      total_area = detail::checkedPositiveSum(total_area, area, "Total area is out of range");
    }
    return total_area;
  }

  ognovenko::rectangle_t ognovenko::getOverallFrameRect(ognovenko::Shape *const shapes[], int count)
  {
    ognovenko::validateShapes(shapes, count);
    constexpr long double half = 0.5L;
    const ognovenko::rectangle_t first = shapes[0]->getFrameRect();
    detail::validatePositive(first.width, "Frame rectangle width must be positive");
    detail::validatePositive(first.height, "Frame rectangle height must be positive");
    double left = detail::checkedToDouble(
        static_cast< long double >(first.pos.x) - first.width * half, "Frame rectangle bounds are out of range");
    double right = detail::checkedToDouble(
        static_cast< long double >(first.pos.x) + first.width * half, "Frame rectangle bounds are out of range");
    double bottom = detail::checkedToDouble(
        static_cast< long double >(first.pos.y) - first.height * half, "Frame rectangle bounds are out of range");
    double top = detail::checkedToDouble(
        static_cast< long double >(first.pos.y) + first.height * half, "Frame rectangle bounds are out of range");

    for (int i = 1; i < count; ++i)
    {
      const ognovenko::rectangle_t frame = shapes[i]->getFrameRect();
      detail::validatePositive(frame.width, "Frame rectangle width must be positive");
      detail::validatePositive(frame.height, "Frame rectangle height must be positive");
      const double current_left = detail::checkedToDouble(
          static_cast< long double >(frame.pos.x) - frame.width * half, "Frame rectangle bounds are out of range");
      const double current_right = detail::checkedToDouble(
          static_cast< long double >(frame.pos.x) + frame.width * half, "Frame rectangle bounds are out of range");
      const double current_bottom = detail::checkedToDouble(
          static_cast< long double >(frame.pos.y) - frame.height * half, "Frame rectangle bounds are out of range");
      const double current_top = detail::checkedToDouble(
          static_cast< long double >(frame.pos.y) + frame.height * half, "Frame rectangle bounds are out of range");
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

    const double width
        = detail::checkedToDouble(static_cast< long double >(right) - left, "Overall frame width is out of range");
    const double height
        = detail::checkedToDouble(static_cast< long double >(top) - bottom, "Overall frame height is out of range");
    detail::validatePositive(width, "Overall frame width must be positive");
    detail::validatePositive(height, "Overall frame height must be positive");
    const ognovenko::point_t pos = {detail::checkedToDouble(static_cast< long double >(left) + width * half,
                                        "Overall frame center is out of range"),
        detail::checkedToDouble(
            static_cast< long double >(bottom) + height * half, "Overall frame center is out of range")};
    return {width, height, pos};
  }

  ognovenko::figures_info_t ognovenko::getFiguresInfo(ognovenko::Shape *const shapes[], int count)
  {
    const double total_area = ognovenko::getTotalArea(shapes, count);
    const ognovenko::rectangle_t overall_frame = ognovenko::getOverallFrameRect(shapes, count);
    return {total_area, overall_frame};
  }

  void ognovenko::printFrameRect(const ognovenko::rectangle_t &frame)
  {
    std::cout << "  Frame rectangle: width = " << frame.width;
    std::cout << ", height = " << frame.height;
    std::cout << ", center = (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }

  void ognovenko::printFigures(
      ognovenko::Shape *const shapes[], const char *const names[], int count, const ognovenko::figures_info_t &info)
  {
    ognovenko::validateShapes(shapes, count);
    for (int i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const ognovenko::rectangle_t frame = shapes[i]->getFrameRect();
      std::cout << names[i] << '\n';
      std::cout << "  Area: " << area << '\n';
      ognovenko::printFrameRect(frame);
    }
    std::cout << "Total area: " << info.total_area << '\n';
    std::cout << "Overall frame rectangle:\n";
    ognovenko::printFrameRect(info.overall_frame);
  }

  ognovenko::figures_info_t ognovenko::scaleAllFigures(
      ognovenko::Shape *const shapes[], int count, const ognovenko::point_t &pivot, double factor)
  {
    ognovenko::validateShapes(shapes, count);
    detail::validatePositive(factor, "Scale factor must be positive");
    if (factor == 1.0)
    {
      return ognovenko::getFiguresInfo(shapes, count);
    }

    for (int i = 0; i < count; ++i)
    {
      const ognovenko::point_t old_center = shapes[i]->getCenter();
      const long double new_x
          = static_cast< long double >(pivot.x) + (static_cast< long double >(old_center.x) - pivot.x) * factor;
      const long double new_y
          = static_cast< long double >(pivot.y) + (static_cast< long double >(old_center.y) - pivot.y) * factor;
      const ognovenko::point_t new_center = {detail::checkedToDouble(new_x, "Scaled figure position is out of range"),
          detail::checkedToDouble(new_y, "Scaled figure position is out of range")};
      shapes[i]->move(new_center);
      shapes[i]->scale(factor);
    }

    return ognovenko::getFiguresInfo(shapes, count);
  }

  void ognovenko::deleteFigures(ognovenko::Shape *shapes[], int count) noexcept
  {
    for (int i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  int main()
  {
    constexpr int invalid_input_exit_code = 1;
    constexpr int internal_error_exit_code = 2;
    constexpr int decimal_places = 2;
    constexpr int count = 3;
    const ognovenko::point_t rectangle_center = {-2.0, -1.0};
    const double rectangle_width = 4.0;
    const double rectangle_height = 2.0;
    const ognovenko::point_t xquare_center = {4.0, 1.0};
    const double xquare_diagonal = 3.0;
    const ognovenko::point_t rubber_outer_center = {8.0, 1.0};
    const double rubber_outer_radius = 5.0;
    const ognovenko::point_t rubber_inner_center = {9.0, 2.0};
    const double rubber_inner_radius = 1.5;
    const char *const names[count] = {"Rectangle", "Xquare", "Rubber"};
    ognovenko::Shape *shapes[count] = {nullptr, nullptr, nullptr};
    int exit_code = 0;

    try
    {
      shapes[0] = new ognovenko::Rectangle(rectangle_center, rectangle_width, rectangle_height);
      shapes[1] = new ognovenko::Xquare(xquare_center, xquare_diagonal);
      shapes[2]
          = new ognovenko::Rubber(rubber_outer_center, rubber_outer_radius, rubber_inner_center, rubber_inner_radius);

      std::cout << std::fixed << std::setprecision(decimal_places);
      std::cout << "Before scaling:\n";
      const ognovenko::figures_info_t before_info = ognovenko::getFiguresInfo(shapes, count);
      ognovenko::printFigures(shapes, names, count, before_info);

      ognovenko::point_t pivot = {};
      double factor = 0.0;
      if (!(std::cin >> pivot.x >> pivot.y >> factor) || !(factor > 0.0))
      {
        std::cerr << "Invalid input: expected a point and a positive scale factor\n";
        exit_code = invalid_input_exit_code;
      }
      else
      {
        const ognovenko::figures_info_t after_info = ognovenko::scaleAllFigures(shapes, count, pivot, factor);
        std::cout << "After scaling:\n";
        ognovenko::printFigures(shapes, names, count, after_info);
      }
    }
    catch (const std::exception &error)
    {
      std::cerr << "Error: " << error.what() << '\n';
      exit_code = internal_error_exit_code;
    }
    catch (...)
    {
      std::cerr << "Error: unknown exception\n";
      exit_code = internal_error_exit_code;
    }

    ognovenko::deleteFigures(shapes, count);
    return exit_code;
  }
