#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <fstream>

namespace khaustov {
  const int MAX_SIZE = 100;

  bool checkParameters(int argc, char* argv[]);
  bool checkFile(std::ifstream& file);
  bool checkFile(std::ofstream& file);

  int min(int rows, int cols);
  int max(int rows, int cols);
  long long max(long long num1, long long num2);

  void assembleArrayOnTheStack(std::ifstream& input_file, int matrix[][MAX_SIZE], int& rows, int& cols);
  void freeMatrix(int** matrix, int rows);
  int** createMatrix(const int rows, const int cols);
  int** assembleArrayInTheFreeStore(std::ifstream& input_file, int& rows, int& cols);
}

#endif
