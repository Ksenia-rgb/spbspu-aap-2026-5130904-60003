#include "matrix-functions.hpp"

#include <iostream>
#include <stdexcept>

namespace babushkina {
  void deleteMatrix(int **m, int rows)
  {
    if (m == nullptr) {
      return;
    }
    for (int i = 0; i < rows; i++) {
      delete[] m[i];
    }
    delete[] m;
  }

  int **allocateMatrix(int rows, int cols)
  {
    if (rows <= 0 || cols <= 0) {
      throw std::invalid_argument("ERROR: bad size");
    }
    int **const m = new int *[rows]();
    try {
      for (int i = 0; i < rows; i++) {
        m[i] = new int[cols]();
      }
    } catch (...) {
      deleteMatrix(m, rows);
      throw;
    }
    return m;
  }

  bool readMatrix(std::istream &in, int **matrix, int rows, int cols)
  {
    for (int i = 0; i < rows; ++i) {
      for (int j = 0; j < cols; ++j) {
        if (!(in >> matrix[i][j])) {
          return false;
        }
      }
    }
    char extra = '\0';
    if (in >> extra) {
      return false;
    }
    return true;
  }

  bool readMatrix(std::istream &in, int matrix[][MAX_SIZE], int rows, int cols)
  {
    int *ptrs[MAX_SIZE];
    for (int i = 0; i < rows; i++) {
      ptrs[i] = matrix[i];
    }
    return readMatrix(in, ptrs, rows, cols);
  }
}
