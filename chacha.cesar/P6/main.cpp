#include <iostream>
#include <stdexcept>
#include <utility>

#include "square.hpp"
#include "diamond.hpp"
#include "composite-shape.hpp"

int main()
{
  using namespace chacha;

  try
  {
    CompositeShape composite;
    composite.append(new Square(5.0, {0.0, 0.0}));
    composite.append(new Diamond(4.0, 6.0, {10.0, 10.0}));

    double x = 0.0;
    double y = 0.0;
    double scale = 1.0;

    if (!(std::cin >> x >> y >> scale))
    {
      std::cout << "Square area: " << composite.first()->getArea() << "\n";
      std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
      throw std::invalid_argument("Error: invalid input");
    }

    if (scale <= 0)
    {
      std::cout << "Square area: " << composite.first()->getArea() << "\n";
      std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
      throw std::invalid_argument("Error: scale must be positive");
    }

    composite.scale(scale);
    composite.move({x, y});

    std::cout << "Square area: " << composite.first()->getArea() << "\n";
    std::cout << "Diamond area: " << composite.last()->getArea() << "\n";
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
