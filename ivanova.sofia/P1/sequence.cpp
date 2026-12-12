#include "sequence.hpp"
#include <iostream>
#include "pythagoras.hpp"

int ivanova::processSequence(std::istream &in, int &tripleCounter, int &minElementsCounter)
{
  tripleCounter = 0;
  minElementsCounter = 0;

  int x = 0;
  int y = 0;
  int z = 0;

  int minNum = 0;

  if (!(in >> x)) {
    std::cerr << "ERROR: x must be a number" << "\n";
    return 1;
  }

  if (x != 0) {
    minNum = x;
    minElementsCounter = 1;

    if (!(in >> y)) {
      std::cerr << "ERROR: y must be a number" << "\n";
      return 1;
    }

    if (y != 0) {
      if (y < minNum) {
        minNum = y;
        minElementsCounter = 1;
      } else if (y == minNum) {
        minElementsCounter++;
      }

      while (true) {
        if (!(in >> z)) {
          std::cerr << "ERROR: z must be a number" << "\n";
          return 1;
        }
        if (z == 0) {
          break;
        }

        if (z < minNum) {
          minNum = z;
          minElementsCounter = 1;
        } else if (z == minNum) {
          minElementsCounter++;
        }

        if (isPythagoreanTriple(x, y, z)) {
          tripleCounter++;
        }

        x = y;
        y = z;
      }
    }
  }
  return 0;
}
