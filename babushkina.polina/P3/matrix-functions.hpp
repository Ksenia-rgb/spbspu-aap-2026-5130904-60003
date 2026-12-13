#ifndef MATRIX_FUNCTIONS_HPP
#define MATRIX_FUNCTIONS_HPP

#include <iosfwd>


namespace babushkina {
  const int MAX_SIZE = 100;
  
  void deleteMatrix(int **m, int rows);
  int **allocateMatrix(int rows, int cols);
  bool readMatrix(std::istream &in, int **matrix, int rows, int cols);
  bool readMatrix(std::istream &in, int matrix[][MAX_SIZE], int rows, int cols);
}

#endif
