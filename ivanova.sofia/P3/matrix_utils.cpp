#include "matrix_utils.hpp"

int **ivanova::allocateMatrix(int rows, int cols)
{
  int **const m = new int *[rows]();
  try
  {
    for (int i = 0; i < rows; ++i)
    {
      m[i] = new int[cols]();
    }
  }
  catch (...)
  {
    for (int i = 0; i < rows; ++i)
    {
      delete[] m[i];
    }
    delete[] m;
    throw;
  }
  return m;
}

void ivanova::freeMatrix(int **m, int rows)
{
  if (m == nullptr)
  {
    return;
  }
  for (int i = 0; i < rows; ++i)
  {
    delete[] m[i];
  }
  delete[] m;
}

bool ivanova::readMatrix(std::istream &in, int **m, int rows, int cols)
{
  for (int i = 0; i < rows; i++)
  {
    for (int j = 0; j < cols; j++)
    {
      if (!(in >> m[i][j]))
      {
        return false;
      }
    }
  }
  return true;
}

void ivanova::writeMatrix(std::ostream &out, int **m, int rows, int cols)
{
  for (int i = 0; i < rows; i++)
  {
    for (int j = 0; j < cols; j++)
    {
      out << m[i][j] << " ";
    }
    out << "\n";
  }
}
