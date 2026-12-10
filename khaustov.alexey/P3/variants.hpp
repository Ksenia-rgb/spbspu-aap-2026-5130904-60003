#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include "matrix.hpp"

namespace khaustov {
  void maxSumSdg(int matrix[][MAX_SIZE], int rows, int cols, long long& max_sum);
  void maxSumSdg(int** matrix, int rows, int cols, long long& max_sum);
}

#endif
