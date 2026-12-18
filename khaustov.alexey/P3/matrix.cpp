#include "matrix.hpp"
#include <iostream>
#include <string>
#include <stdexcept>

bool khaustov::checkParameters(int argc, char* argv[])
{
  if (argc < 4) {
    std::cerr << "Not enough arguments\n";
    return false;
  }
  if (argc > 4) {
    std::cerr << "Too many arguments\n";
    return false;
  }

  const std::string first_parameter = argv[1];
  if (first_parameter.length() != 1) {
    std::cerr << "First parameter must be 1 or 2\n";
    return false;
  }

  if (first_parameter != "1" && first_parameter != "2") {
    std::cerr << "First parameter must be 1 or 2\n";
    return false;
  }
  return true;
}

bool khaustov::checkFile(std::ifstream& file)
{
  if (!file || !file.is_open()) {
    std::cerr << "ERROR: cannot open file\n";
    return false;
  }
  return true;
}

bool khaustov::checkFile(std::ofstream& file)
{
  if (!file || !file.is_open()) {
    std::cerr << "ERROR: cannot open file\n";
    return false;
  }
  return true;
}

int khaustov::min(int rows, int cols)
{
  if (rows > cols) {
    return cols;
  } else {
    return rows;
  }
}

int khaustov::max(int rows, int cols)
{
  if (rows < cols) {
    return cols;
  } else {
    return rows;
  }
}

long long khaustov::max(long long num1, long long num2)
{
  if (num1 < num2) {
    return num2;
  } else {
    return num1;
  }
}

void khaustov::assembleArrayOnTheStack(std::ifstream& input_file, int matrix[][MAX_SIZE], int& rows, int& cols)
{
  if (!(input_file >> rows) || !(input_file >> cols)) {
    throw std::invalid_argument("Invalid argument\n");
  }

  if (rows > MAX_SIZE || cols > MAX_SIZE || rows < 0 || cols < 0) {
    throw std::out_of_range("Dimensions exceed MAX_SIZE\n");
  }

  int number = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (!(input_file >> number)) {
        throw std::invalid_argument("Invalid argument\n");
      }
      matrix[i][j] = number;
    }
  }
  std::string extra;
  if (input_file >> extra) {
    throw std::invalid_argument("Too many elements\n");
  }
}

void khaustov::freeMatrix(int** matrix, int rows)
{
  for (int i = 0; i < rows; i++) {
    delete[] matrix[i];
  }
  delete[] matrix;
}

int** khaustov::createMatrix(const int rows, const int cols)
{
  int** const matrix = new int*[rows]();

  try {
    for (int i = 0; i < rows; i++) {
      matrix[i] = new int[cols]();
    }
  } catch (...) {
    freeMatrix(matrix, rows);
    throw;
  }

  return matrix;
}

int** khaustov::assembleArrayInTheFreeStore(std::ifstream& input_file, int& rows, int& cols)
{
  if (!(input_file >> rows) || !(input_file >> cols)) {
    throw std::invalid_argument("Invalid argument\n");
  }

  if (rows > MAX_SIZE || cols > MAX_SIZE || rows < 0 || cols < 0) {
    throw std::out_of_range("Dimensions exceed MAX_SIZE\n");
  }

  int** const matrix = createMatrix(rows, cols);

  int number = 0;
  for (int i = 0; i < rows; i++) {
    for (int j = 0; j < cols; j++) {
      if (!(input_file >> number)) {
        freeMatrix(matrix, rows);
        throw std::invalid_argument("Invalid argument\n");
      }
      matrix[i][j] = number;
    }
  }
  std::string extra;
  if (input_file >> extra) {
    freeMatrix(matrix, rows);
    throw std::invalid_argument("Too many elements\n");
  }
  return matrix;
}
