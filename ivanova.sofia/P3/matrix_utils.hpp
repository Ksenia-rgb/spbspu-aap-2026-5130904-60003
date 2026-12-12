#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <istream>
#include <ostream>

namespace ivanova
{
  int** allocateMatrix(int rows, int cols);
  void freeMatrix(int** m, int rows);
  bool readMatrix(std::istream &in, int** m, int rows, int cols);
  void writeMatrix(std::ostream &out, int** m, int rows, int cols);
}

#endif
