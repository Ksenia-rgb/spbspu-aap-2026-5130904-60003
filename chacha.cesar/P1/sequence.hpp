#ifndef SEQUENCE_HPP
#define SEQUENCE_HPP

#include <iostream>

namespace chacha
{
  struct Result
  {
    bool has_sub_max = false;
    int sub_max = 0;
    int max_even_run = 0;
  };

  class SequenceProcessor
  {
  public:
    bool process(std::istream& in, Result& r);
  };
}

#endif
