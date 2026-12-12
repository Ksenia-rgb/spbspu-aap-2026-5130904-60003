#include "variants.hpp"
#include <fstream>
#include <iostream>
#include <string>

namespace
{
  const int MAX_SIZE = 1000;
}

int main(int argc, char *argv[])
{
  if (argc != 4)
  {
    std::cerr << "Invalid number of arguments\n";
    return 1;
  }

  const std::string mode = argv[1];

  if (mode != "1" && mode != "2")
  {
    std::cerr << "Invalid mode\n";
    return 1;
  }

  std::ifstream input_file(argv[2]);
  if (!input_file.is_open())
  {
    std::cerr << "Cannot open input file\n";
    return 1;
  }

  std::ofstream output_file(argv[3]);
  if (!output_file.is_open())
  {
    std::cerr << "Cannot open output file\n";
    return 1;
  }

  int rows = 0;
  int cols = 0;

  if (!(input_file >> rows >> cols))
  {
    std::cerr << "Invalid matrix dimensions\n";
    return 1;
  }

  if (rows == 0 && cols == 0)
  {
    output_file << 0 << '\n';
    return 0;
  }

  if (rows <= 0 || cols <= 0 || rows > MAX_SIZE || cols > MAX_SIZE)
  {
    std::cerr << "Invalid matrix dimensions\n";
    return 1;
  }

  int best_row = 1;
  bool success = false;

  try
  {
    if (mode == "1")
    {
      success = processStaticVariant(input_file, rows, cols, best_row);
    }
    else
    {
      success = processDynamicVariant(input_file, rows, cols, best_row);
    }
  }
  catch (...)
  {
    std::cerr << "Memory allocation failed\n";
    return 1;
  }

  if (!success)
  {
    std::cerr << "Invalid matrix data\n";
    return 1;
  }

  output_file << best_row << '\n';
  return 0;
}
