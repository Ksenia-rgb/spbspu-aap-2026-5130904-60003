#ifndef UTILS_HPP
#define UTILS_HPP

#include <fstream>

namespace andreikovets
{
  const int max_size = 100;

  int readAndCheckArg(int argc, char* argv[]);

  void readRowsAndCols(std::ifstream& input, int& rows, int& cols);
  int** allocateMatrix(int rows, int cols);
  void freeMatrix(int** matrix, int rows);
  void readMatrix(std::ifstream& input, int** matrix, int rows, int cols);
  void readMatrix(std::ifstream& input, int matrix[][max_size], int rows, int cols);
}

#endif
