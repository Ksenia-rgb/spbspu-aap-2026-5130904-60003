#include "sequence.hpp"

#include <iostream>

int main()
{
  int sub_max = 0;
  int mon_dec = 0;
  const int status = babushkina::processSequence(sub_max, mon_dec);

  if (status == 1)
  {
    std::cerr << "Error data format\n";
    return 1;
  }
  if (status == 2)
  {
    std::cerr << "ERROR: the sequence is too short\n";
    std::cout << mon_dec << "\n";
    return 2;
  }

  std::cout << sub_max << "\n";
  std::cout << mon_dec << "\n";
  return 0;
}
