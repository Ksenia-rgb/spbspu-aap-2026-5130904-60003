#include <fstream>
#include <iostream>
#include <string>
#include "matrix_io.hpp"
#include "variant_math.hpp"

int main(int argc, char *argv[])
{
  const int error_arguments = 1;
  const int error_input = 2;
  const int args_count = 4;

  if (argc != args_count)
  {
    std::cerr << "ERROR: invalid arguments\n";
    return error_arguments;
  }

  const std::string mode = argv[1];
  const bool is_stack = (mode == "1");
  const bool is_heap = (mode == "2");
  if (!is_stack && !is_heap)
  {
    std::cerr << "ERROR: first parameter must be 1 or 2\n";
    return error_arguments;
  }

  std::ifstream in(argv[2]);
  std::ofstream out(argv[3]);
  if (!in || !out)
  {
    std::cerr << "ERROR: cannot open files\n";
    return error_input;
  }

  int rows = 0;
  int cols = 0;
  if (!(in >> rows >> cols) || (rows < 0) || (cols < 0))
  {
    std::cerr << "ERROR: invalid matrix dimensions\n";
    return error_input;
  }
  const std::size_t size = static_cast< std::size_t >(rows) * static_cast< std::size_t >(cols);

  bool is_read = false;
  long long result = 0;

  if (is_stack)
  {
    if (size > boretskii::max_stack_size)
    {
      std::cerr << "ERROR: matrix is too big for stack\n";
      return error_input;
    }
    int matrix[boretskii::max_stack_size] = {};
    is_read = boretskii::readMatrix(in, matrix, size);
    if (is_read)
    {
      result = boretskii::findMinSum(matrix, rows, cols);
    }
  }
  else
  {
    int *const matrix = new int[size];
    is_read = boretskii::readMatrix(in, matrix, size);
    if (is_read)
    {
      result = boretskii::findMinSum(matrix, rows, cols);
    }
    delete[] matrix;
  }

  if (!is_read)
  {
    std::cerr << "ERROR: invalid matrix data\n";
    return error_input;
  }

  out << result << "\n";
  return 0;
}
