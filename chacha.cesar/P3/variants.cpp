#include "variants.hpp"

namespace chacha
{
  int countSaddle(const int* a, int rows, int cols)
  {
    int count = 0;
    for (int i = 0; i < rows; ++i)
    {
      for (int j = 0; j < cols; ++j)
      {
        const int value = a[i * cols + j];

        bool min_in_row = true;
        for (int k = 0; k < cols; ++k)
        {
          if (a[i * cols + k] < value)
          {
            min_in_row = false;
            break;
          }
        }

        bool max_in_col = true;
        for (int k = 0; k < rows; ++k)
        {
          if (a[k * cols + j] > value)
          {
            max_in_col = false;
            break;
          }
        }

        if (min_in_row && max_in_col)
        {
          ++count;
        }
      }
    }
    return count;
  }
}
