#include "matrix-utils.hpp"

int **allocateMatrix(int rows, int cols)
{
  int **const matrix = new int *[rows]
  {
  };

  try
  {
    for (int i = 0; i < rows; ++i)
    {
      matrix[i] = new int[cols];
    }
  }
  catch (...)
  {
    for (int i = 0; i < rows; ++i)
    {
      delete[] matrix[i];
    }
    delete[] matrix;
    throw;
  }

  return matrix;
}

int readMatrix(std::ifstream &input_file, int **const matrix, int rows, int cols)
{
  for (int i = 0; i < rows; ++i)
  {
    for (int j = 0; j < cols; ++j)
    {
      if (!(input_file >> matrix[i][j]))
      {
        return 1;
      }
    }
  }

  return 0;
}

void deleteMatrix(int **const matrix, int rows)
{
  if (matrix == nullptr)
  {
    return;
  }

  for (int i = 0; i < rows; ++i)
  {
    delete[] matrix[i];
  }

  delete[] matrix;
}

int findLongestRow(int **const matrix, int rows, int cols)
{
  int best_row = 1;
  int max_length = 1;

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

  return best_row;
}
