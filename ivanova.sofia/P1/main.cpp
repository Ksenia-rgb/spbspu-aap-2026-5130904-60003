#include <iostream>

#include "sequence.hpp"

int main()
{
  int triple_counter = 0;
  int min_elements_counter = 0;

  if (ivanova::processSequence(std::cin, triple_counter, min_elements_counter) != 0)
  {
    return 1;
  }

  std::cout << triple_counter << "\n";
  std::cout << min_elements_counter << "\n";

  return 0;
}
