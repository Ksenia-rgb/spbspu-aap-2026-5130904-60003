#include <algorithm>
#include <iostream>
#include <stdexcept>

#include "rectangle.hpp"
#include "triangle.hpp"
#include "complexquad.hpp"

namespace
{
  using binkovsky::point_t;
  using binkovsky::rectangle_t;
  using binkovsky::Shape;

  void destroyShapes(Shape ** shapes, size_t size)
  {
    for (size_t i = 0; i < size; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }

  void printFrame(std::ostream & out, const rectangle_t & frame)
  {
    out << frame.width << " " << frame.height << " "
        << frame.pos.x << " " << frame.pos.y;
  }

  rectangle_t getTotalFrame(Shape ** shapes, size_t size)
  {
    if (size == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (size_t i = 1; i < size; ++i)
    {
      rectangle_t fr = shapes[i]->getFrameRect();
      minX = std::min(minX, fr.pos.x - fr.width / 2.0);
      maxX = std::max(maxX, fr.pos.x + fr.width / 2.0);
      minY = std::min(minY, fr.pos.y - fr.height / 2.0);
      maxY = std::max(maxY, fr.pos.y + fr.height / 2.0);
    }

    return {maxX - minX, maxY - minY, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void printInfo(std::ostream & out, Shape ** shapes, size_t size)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < size; ++i)
    {
      double area = shapes[i]->getArea();
      totalArea += area;
      out << area << " ";
    }
    out << totalArea << "\n";

    for (size_t i = 0; i < size; ++i)
    {
      printFrame(out, shapes[i]->getFrameRect());
      out << " ";
    }
    printFrame(out, getTotalFrame(shapes, size));
    out << "\n";
  }

  void scaleShapes(Shape ** shapes, size_t size, const point_t & point, double k)
  {
    for (size_t i = 0; i < size; ++i)
    {
      shapes[i]->move(-point.x, -point.y);
      shapes[i]->scale(k);
      shapes[i]->move(point.x, point.y);
    }
  }
}

int main()
{
  using namespace binkovsky;

  const size_t size = 3;
  Shape * shapes[size] = {};

  try
  {
    shapes[0] = new Rectangle({0.0, 0.0}, 4.0, 2.0);
    shapes[1] = new Triangle({0.0, 0.0}, {4.0, 0.0}, {2.0, 3.0});
    shapes[2] = new Complexquad({0.0, 0.0}, {4.0, 4.0}, {4.0, 0.0}, {0.0, 4.0});
  }
  catch (const std::exception & e)
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  printInfo(std::cout, shapes, size);

  point_t scalePoint = {0.0, 0.0};
  double k = 0.0;

  if (!(std::cin >> scalePoint.x >> scalePoint.y >> k) || k <= 0.0)
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: invalid scale parameters\n";
    return 1;
  }

  try
  {
    scaleShapes(shapes, size, scalePoint, k);
  }
  catch (const std::exception & e)
  {
    destroyShapes(shapes, size);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  printInfo(std::cout, shapes, size);

  destroyShapes(shapes, size);
  return 0;
}
