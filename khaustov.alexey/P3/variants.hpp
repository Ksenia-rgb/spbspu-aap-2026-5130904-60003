#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include "matrix.hpp"

namespace khaustov {
  void maxSumSdg(int matrix[][MAX_SIZE], const int rows, const int cols, long long& max_sum);
  void maxSumSdg(int** matrix, const int rows, const int cols, long long& max_sum);
}

#endif
