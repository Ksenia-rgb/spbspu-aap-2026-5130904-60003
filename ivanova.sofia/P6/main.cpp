#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/base-types.hpp"
#include "../common/ellipse.hpp"
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "composite-methods.hpp"
#include "composite-shape.hpp"

namespace ivanova
{
  const double rect_width = 6.0;
  const double rect_height = 4.0;
  const double rect_x = 3.0;
  const double rect_y = 2.0;

  const double ellipse_r1 = 3.0;
  const double ellipse_r2 = 2.0;
  const double ellipse_x = 0.0;
  const double ellipse_y = 0.0;

  const double poly_x1 = 2.0;
  const double poly_y1 = 2.0;
  const double poly_x2 = 6.0;
  const double poly_y2 = 2.0;
  const double poly_x3 = 4.0;
  const double poly_y3 = 6.0;
}

int main()
{
  ivanova::CompositeShape composite;
  try
  {
    const ivanova::Rectangle rect(ivanova::rect_width, ivanova::rect_height, {ivanova::rect_x, ivanova::rect_y});
    const ivanova::Ellipse ellipse(ivanova::ellipse_r1, ivanova::ellipse_r2, {ivanova::ellipse_x, ivanova::ellipse_y});
    const ivanova::point_t pts[] = {{ivanova::poly_x1, ivanova::poly_y1}, {ivanova::poly_x2, ivanova::poly_y2}, {ivanova::poly_x3, ivanova::poly_y3}};
    const ivanova::Polygon poly(pts, 3);

    composite.append(rect);
    composite.preappend(ellipse);
    composite.add(poly, composite.size());

    std::cout << "Before scaling:\n";
    ivanova::printCompositeInfo(composite);

    double point_x = 0.0;
    double point_y = 0.0;
    double factor = 0.0;

    std::cout << "Enter center X, Y and scale factor: ";
    if (!(std::cin >> point_x >> point_y >> factor))
    {
      std::cerr << "Error: wrong input\n";
      return 1;
    }
    ivanova::scaleCompositeAroundPoint(composite, {point_x, point_y}, factor);

    std::cout << "\nAfter scaling:\n";
    ivanova::printCompositeInfo(composite);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
