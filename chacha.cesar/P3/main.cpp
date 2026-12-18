#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include "matrix.hpp"
#include "variants.hpp"

namespace chacha
{
  void run(int argc, char* argv[])
  {
    if (argc != 4)
    {
      std::cerr << "Error: hope 3 arguments\n";
      std::exit(1);
    }

    const std::string num = argv[1];
    if (num != "1" && num != "2")
    {
      std::cerr << "Error: the first parametr have to be 1 or 2 \n";
      std::exit(1);
    }

    std::ifstream in(argv[2]);
    if (!in)
    {
      std::cerr << "Error: can not open the input file\n";
      std::exit(2);
    }

    int rows = 0;
    int cols = 0;
    if (!(in >> rows >> cols) || rows < 0 || cols < 0)
    {
      std::cerr << "Error: negative data\n";
      std::exit(2);
    }

    if (rows != 0 && cols > std::numeric_limits< int >::max() / rows)
    {
      std::cerr << "Error: matriz too big\n";
      std::exit(2);
    }
    const int size = rows * cols;

    int result = 0;

    if (num == "1")
    {
      if (size > max_elements)
      {
        std::cerr << "Error: matriz out of rnage too big\n";
        std::exit(2);
      }
      int fixed[max_elements];
      if (!readMatrix(in, fixed, size))
      {
        std::cerr << "Error: matriz invalid\n";
        std::exit(2);
      }
      result = countSaddle(fixed, rows, cols);
    }
    else
    {
      int* const dynamic = new int[size + 1];
      if (!readMatrix(in, dynamic, size))
      {
        std::cerr << "Error: matriz invalid\n";
        delete[] dynamic;
        std::exit(2);
      }
      result = countSaddle(dynamic, rows, cols);
      delete[] dynamic;
    }

    std::ofstream out(argv[3]);
    if (!out)
    {
      std::cerr << "Error: can not open the output file\n";
      std::exit(2);
    }
    out << result << '\n';
  }
}

int main(int argc, char* argv[])
{
  chacha::run(argc, argv);
  return 0;
}

