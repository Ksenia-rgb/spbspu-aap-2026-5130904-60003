#include "variants.hpp"
#include "matrix-utils.hpp"

namespace
{
  const int MAX_SIZE = 1000;
}

bool processStaticVariant(std::ifstream &input_file, int rows, int cols, int &best_row)
{
  static int matrix[MAX_SIZE][MAX_SIZE];

  for (int i = 0; i < rows; ++i)
  {
    for (int j = 0; j < cols; ++j)
    {
      if (!(input_file >> matrix[i][j]))
      {
        return false;
      }
    }
  }

  int max_length = 1;
  best_row = 1;

  for (int i = 0; i < rows; ++i)
  {
    int current_length = 1;

    for (int j = 1; j < cols; ++j)
    {
      if (matrix[i][j] == matrix[i][j - 1])
      {
        ++current_length;
      }
      else
      {
        current_length = 1;
      }

      if (current_length > max_length)
      {
        max_length = current_length;
        best_row = i + 1;
      }
    }
  }

  return true;
}

bool processDynamicVariant(std::ifstream &input_file, int rows, int cols, int &best_row)
{
  int **const matrix = allocateMatrix(rows, cols);

  try
  {
    if (readMatrix(input_file, matrix, rows, cols) != 0)
    {
      deleteMatrix(matrix, rows);
      return false;
    }

    best_row = findLongestRow(matrix, rows, cols);
    deleteMatrix(matrix, rows);
  }
  catch (...)
  {
    deleteMatrix(matrix, rows);
    throw;
  }

  return true;
}
