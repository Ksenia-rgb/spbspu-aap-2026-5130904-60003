#include <iostream>

#include "sequence.hpp"

int main()
{
  int tripleCounter = 0;
  int minElementsCounter = 0;

  if (ivanova::processSequence(std::cin, tripleCounter, minElementsCounter) != 0)
  {
    return 1;
  }

  std::cout << tripleCounter << "\n";
  std::cout << minElementsCounter << "\n";

  return 0;
}
