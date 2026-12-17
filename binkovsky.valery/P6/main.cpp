#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "triangle.hpp"
#include "complexquad.hpp"
#include "composite-shape.hpp"

namespace
{
  using binkovsky::point_t;
  using binkovsky::rectangle_t;
  using binkovsky::Shape;
  using binkovsky::CompositeShape;

  void printFrame(std::ostream & out, const rectangle_t & frame)
  {
    out << frame.width << " " << frame.height << " "
        << frame.pos.x << " " << frame.pos.y;
  }

  void printInfo(std::ostream & out, CompositeShape & composite)
  {
    out << composite.getArea() << "\n";
    printFrame(out, composite.getFrameRect());
    out << "\n";
  }

  void scaleAroundPoint(CompositeShape & composite, const point_t & point, double k)
  {
    composite.move(-point.x, -point.y);
    composite.scale(k);
    composite.move(point.x, point.y);
  }
}

int main()
{
  using namespace binkovsky;

  CompositeShape composite;

  try
  {
    Rectangle rect({0.0, 0.0}, 4.0, 2.0);
    Triangle tri({0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0});
    Complexquad cq({0.0, 0.0}, {4.0, 4.0}, {4.0, 0.0}, {0.0, 4.0});

    composite.append(&rect);
    composite.append(&tri);
    composite.append(&cq);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  printInfo(std::cout, composite);

  point_t scalePoint = {0.0, 0.0};
  double k = 0.0;

  if (!(std::cin >> scalePoint.x >> scalePoint.y >> k) || k <= 0.0)
  {
    std::cerr << "Error: invalid scale parameters\n";
    return 1;
  }

  try
  {
    scaleAroundPoint(composite, scalePoint, k);
  }
  catch (const std::exception & e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  printInfo(std::cout, composite);

  return 0;
}
