#include <fstream>
#include <iostream>
#include <stdexcept>

#include "utils.hpp"
#include "variants.hpp"

int main(int argc, char* argv[])
{
  try
  {
    int rows = 0, cols = 0;
    int res = 0;
    const int var = andreikovets::readAndCheckArg(argc, argv);

    std::ifstream input(argv[2]);
    if (!input)
    {
      std::cerr << "Cannot open: " << argv[2] << "\n";
      return 1;
    }
    andreikovets::readRowsAndCols(input, rows, cols);

    if (var == 1)
    {
      int matrix[andreikovets::max_size][andreikovets::max_size];
      andreikovets::readMatrix(input, matrix, rows, cols);
      res = andreikovets::findMaxSeqRowNum(matrix, rows, cols);
    }
    else
    {
      int** matrix = nullptr;
      matrix = andreikovets::allocateMatrix(rows, cols);
      try
      {
        andreikovets::readMatrix(input, matrix, rows, cols);
        res = andreikovets::findMaxSeqRowNum(matrix, rows, cols);
      }
      catch (...)
      {
        andreikovets::freeMatrix(matrix, rows);
        throw;
      }
      andreikovets::freeMatrix(matrix, rows);
    }

    std::ofstream output(argv[3]);
    if (!output)
    {
      std::cerr << "Cannot open: " << argv[3] << "\n";
      return 1;
    }
    output << res << "\n";
    input.close();
    output.close();
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << "ERROR: " << e.what() << "\n";
    return 1;
  }
  catch (const std::out_of_range& e)
  {
    std::cerr << "ERROR: " << e.what() << "\n";
    return 1;
  }
  catch (const std::runtime_error& e)
  {
    std::cerr << "ERROR: " << e.what() << "\n";
    return 2;
  }
  return 0;
}
