#ifndef VARIANT_FUNCTIONS_HPP
#define VARIANT_FUNCTIONS_HPP

#include "matrix-functions.hpp"

namespace babushkina {
  long long maxSumParallelMinorDiag(int **matrix, int rows, int cols);
  long long maxSumParallelMinorDiag(int matrix[][MAX_SIZE], int rows, int cols);
}

#endif
