#include <iostream>
#include <exception>
#include "rectangle.hpp"
#include "bubble.hpp"
#include "polygon.hpp"
#include "composite-shape.hpp"

namespace boretskii
{
  void printInfo(const Shape& shape)
  {
    rectangle_t frame = shape.getFrameRect();
    std::cout << "Area: " << shape.getArea() 
              << ", Frame: " << frame.width << "x" << frame.height 
              << " at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
  }
}

int main()
{
  try {
    boretskii::CompositeShape comp;

    comp.append(new boretskii::Rectangle({0.0, 0.0}, 10.0, 5.0));
    comp.append(new boretskii::Bubble(3.0, {10.0, 10.0}, {12.0, 12.0}));
    
    boretskii::point_t pts[] = {{-5.0, -5.0}, {5.0, -5.0}, {0.0, 5.0}};
    comp.add(new boretskii::Polygon(pts, 3), 1);

    std::cout << "Size: " << comp.size() << "\n";
    boretskii::printInfo(comp);

    comp.scale(2.0);
    comp.move({10.0, 10.0});
    std::cout << "\nAfter scale & move:\n";
    boretskii::printInfo(comp);

    boretskii::CompositeShape copy = comp; 
    std::cout << "\nCopy size: " << copy.size() << "\n";

    comp.dropFirst();
    std::cout << "Size after dropFirst: " << comp.size() << "\n";
  }
  catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
