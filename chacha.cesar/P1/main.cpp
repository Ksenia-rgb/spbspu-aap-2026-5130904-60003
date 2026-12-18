#include <iostream>
#include "sequence.hpp"

int main()
{
  chacha::Result r;
  chacha::SequenceProcessor processor;

  if (!processor.process(std::cin, r))
  {
    std::cerr << "Error: input is not a valid sequence\n";
    return 1;
  }

  int code = 0;
  if (r.has_sub_max)
  {
    std::cout << r.sub_max << '\n';
  }
  else
  {
    std::cerr << "Error: sequence is too short for SUB-MAX\n";
    code = 2;
  }
  std::cout << r.max_even_run << '\n';
  return code;
}
