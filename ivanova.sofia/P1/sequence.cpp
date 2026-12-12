#include "sequence.hpp"

#include <iostream>

#include "pythagoras.hpp"

int ivanova::processSequence(int& triple_counter, int& min_elements_counter)
{
  triple_counter = 0;
  min_elements_counter = 0;

  int x = 0;
  int y = 0;
  int z = 0;

  int min_num = 0;

  if (!(std::cin >> x))
  {
    std::cerr << "ERROR: x must be a number" << "\n";
    return 1;
  }

  if (x != 0)
  {
    min_num = x;
    min_elements_counter = 1;

    if (!(std::cin >> y))
    {
      std::cerr << "ERROR: y must be a number" << "\n";
      return 1;
    }

    if (y != 0)
    {
      if (y < min_num)
      {
        min_num = y;
        min_elements_counter = 1;
      }
      else if (y == min_num)
      {
        min_elements_counter++;
      }

      while (true)
      {
        if (!(std::cin >> z))
        {
          std::cerr << "ERROR: z must be a number" << "\n";
          return 1;
        }
        if (z == 0)
        {
          break;
        }

        if (z < min_num)
        {
          min_num = z;
          min_elements_counter = 1;
        }
        else if (z == min_num)
        {
          min_elements_counter++;
        }

        if (isPythagoreanTriple(x, y, z))
        {
          triple_counter++;
        }

        x = y;
        y = z;
      }
    }
  }
  return 0;
}
