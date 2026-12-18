#include "variant_math.hpp"
#include <algorithm>

namespace boretskii
{
  long long findMinSum(const int *matrix, std::size_t rows, std::size_t cols)
  {
    const int size = static_cast< int >(std::min(rows, cols));
    const int stride = static_cast< int >(cols);

    long long min_sum = 0;
    bool is_found = false;
    for (int diag = 0; diag <= (2 * size - 2); ++diag)
    {
      if (diag == (size - 1))
      {
        continue;
      }

      int first_row = 0;
      if (diag > (size - 1))
      {
        first_row = diag - size + 1;
      }
      int last_row = size - 1;
      if (diag < (size - 1))
      {
        last_row = diag;
      }

      long long current_sum = 0;
      for (int row = first_row; row <= last_row; ++row)
      {
        current_sum += matrix[row * stride + (diag - row)];
      }

      if (!is_found || (current_sum < min_sum))
      {
        min_sum = current_sum;
        is_found = true;
      }
    }
    return min_sum;
  }
}
