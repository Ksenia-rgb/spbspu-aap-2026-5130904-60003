#include "utils.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

int andreikovets::readAndCheckArg(int argc, char* argv[])
{
  if (argc > 4)
  {
    throw std::invalid_argument("Too many argument");
  }
  else if (argc < 4)
  {
    throw std::invalid_argument("Not enough arguments");
  }
  int var = 0;
  try
  {
    var = std::stoi(argv[1]);
  }
  catch (...)
  {
    throw std::invalid_argument("First parameter is not a number");
  }
  if (var > 2 || var < 1)
  {
    throw std::out_of_range("First parameter is out of range");
  }
  return var;
}

void andreikovets::readRowsAndCols(std::ifstream& input, int& rows, int& cols)
{
  if (!(input >> rows >> cols))
  {
    throw std::runtime_error("Size read error");
  }
  if (rows > max_size || cols > max_size)
  {
    throw std::runtime_error("Cols or rows exceed max_size");
  }
}

int** andreikovets::allocateMatrix(int rows, int cols)
{
  int** const m = new int*[rows]();
  try
  {
    for (int i = 0; i < rows; i++)
    {
      m[i] = new int[cols]();
    }
  }
  catch (...)
  {
    for (int i = 0; i < rows; i++)
    {
      delete[] m[i];
    }
    delete[] m;
    throw;
  }
  return m;
}

void andreikovets::freeMatrix(int** matrix, int rows)
{
  if (matrix == nullptr)
  {
    return;
  }
  for (int i = 0; i < rows; i++)
  {
    delete[] matrix[i];
  }
  delete[] matrix;
}

void andreikovets::readMatrix(std::ifstream& input, int** matrix, int rows, int cols)
{
  for (int i = 0; i < rows; i++)
  {
    for (int j = 0; j < cols; j++)
    {
      if (!(input >> matrix[i][j]))
      {
        throw std::runtime_error("Invalid matrix data");
      }
    }
  }
}

void andreikovets::readMatrix(std::ifstream& input, int matrix[][max_size], int rows, int cols)
{
  for (int i = 0; i < rows; i++)
  {
    for (int j = 0; j < cols; j++)
    {
      if (!(input >> matrix[i][j]))
      {
        throw std::runtime_error("Invalid matrix data");
      }
    }
  }
}
