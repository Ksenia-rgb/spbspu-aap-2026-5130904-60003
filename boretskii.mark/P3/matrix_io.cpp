#include "matrix_io.hpp"

namespace boretskii
{
  bool readMatrix(std::istream &input, int *matrix, std::size_t size)
  {
    for (std::size_t i = 0; i < size; ++i)
    {
      if (!(input >> matrix[i]))
      {
        return false;
      }
    }
    return true;
  }
}
