#include <fstream>
#include <iostream>
#include <string>

#include "matrix_utils.hpp"
#include "variants.hpp"

int main(int argc, char* argv[])
{
  if (argc < 4)
  {
    std::cerr << "Not enough arguments\n";
    return 1;
  }
  else if (argc > 4)
  {
    std::cerr << "Too many arguments\n";
    return 1;
  }

  int mode = 0;
  try
  {
    mode = std::stoi(argv[1]);
  }
  catch (...)
  {
    std::cerr << "First parameter is not a number\n";
    return 1;
  }

  if (mode > 2 || mode < 1)
  {
    std::cerr << "First parametr is out of range\n";
    return 1;
  }

  std::ifstream in(argv[2]);
  std::ofstream out(argv[3]);
  if (!in.is_open() || !out.is_open())
  {
    std::cerr << "File cannot be open\n";
    return 2;
  }

  int rows = 0;
  int cols = 0;
  if (!(in >> rows >> cols))
  {
    std::cerr << "Invalid file format\n";
    return 2;
  }
  if (rows <= 0 || cols <= 0)
  {
    out << rows << " " << cols << "\n";
    return 0;
  }

  if (mode == 1)
  {
    const int MAX_SIZE = 100;

    if (rows > MAX_SIZE || cols > MAX_SIZE)
    {
      std::cerr << "Matrix size is too big\n";
      return 2;
    }

    int matrix[MAX_SIZE][MAX_SIZE]{};
    int* row_ptrs[MAX_SIZE]{};
    for (int i = 0; i < rows; i++)
    {
      row_ptrs[i] = matrix[i];
    }

    if (!ivanova::readMatrix(in, row_ptrs, rows, cols))
    {
      std::cerr << "Error reading matrix element\n";
      return 2;
    }

    ivanova::spiralFromLeftBottom(row_ptrs, rows, cols);
    ivanova::writeMatrix(out, row_ptrs, rows, cols);
  }

  else if (mode == 2)
  {
    int** matrix = nullptr;
    try
    {
      matrix = ivanova::allocateMatrix(rows, cols);
    }
    catch (const std::bad_alloc&)
    {
      std::cerr << "ERROR: cannot allocate matrix\n";
      return 1;
    }

    if (!ivanova::readMatrix(in, matrix, rows, cols))
    {
      std::cerr << "Error reading matrix element\n";
      ivanova::freeMatrix(matrix, rows);
      return 2;
    }

    ivanova::spiralFromLeftBottom(matrix, rows, cols);
    ivanova::writeMatrix(out, matrix, rows, cols);
    ivanova::freeMatrix(matrix, rows);
  }
  out.close();
  return 0;
}
