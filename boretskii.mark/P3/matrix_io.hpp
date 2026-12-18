#ifndef MATRIX_IO_HPP
#define MATRIX_IO_HPP
#include <iostream>
#include <cstddef>

namespace boretskii
{
  const std::size_t max_stack_size = 10000;
  bool readMatrix(std::istream &input, int *matrix, std::size_t size);
}

#endif
