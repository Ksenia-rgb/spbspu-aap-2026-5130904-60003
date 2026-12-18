#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <fstream>

namespace chacha
{
  const int max_elements = 10000;

  bool readMatrix(std::ifstream& in, int* a, int size);
}

#endif

