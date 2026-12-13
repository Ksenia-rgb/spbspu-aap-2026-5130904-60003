#include "variant-functions.hpp"

#include <climits>

namespace babushkina {
  long long maxSumParallelMinorDiag(int **matrix, int rows, int cols)
  {
    long long max_sum = LLONG_MIN;
    long long cur_sum = 0;
    int j = 0;
    for (int k = 0; k <= rows + cols - 2; k++) {
      if (k == cols - 1) {
        continue;
      }
      for (int i = 0; i < rows && i <= k; i++) {
        j = k - i;
        if (j < cols) {
          cur_sum += matrix[i][j];
        }
      }
      if (max_sum < cur_sum) {
        max_sum = cur_sum;
      }
      cur_sum = 0;
    }
    return max_sum;
  }

  long long maxSumParallelMinorDiag(int matrix[][MAX_SIZE], int rows, int cols)
  {
    int *ptrs[MAX_SIZE];
    for (int i = 0; i < rows; i++) {
      ptrs[i] = matrix[i];
    }
    return maxSumParallelMinorDiag(ptrs, rows, cols);
  }
}
