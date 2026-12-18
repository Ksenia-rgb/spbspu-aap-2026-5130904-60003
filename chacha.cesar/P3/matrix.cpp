#include "matrix.hpp"

namespace chacha
{
  bool readMatrix(std::ifstream& in, int* a, int size)
  {
    for (int i = 0; i < size; ++i)
    {
      if (!(in >> a[i]))
      {
        return false;
      }
    }
    return true;
  }
}
