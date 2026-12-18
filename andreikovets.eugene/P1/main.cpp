#include <iostream>
#include <stdexcept>

#include "sequence.hpp"

int main()
{
  long long count_more_prev = 0;
  long long max_len = 0;
  try
  {
    andreikovets::readAndCalcSeq(count_more_prev, max_len);
  }
  catch (const std::exception& e)
  {
    std::cerr << "ERROR: " << e.what() << "\n";
    return 1;
  }
  std::cout << count_more_prev << "\n";
  std::cout << max_len << "\n";
  return 0;
}
