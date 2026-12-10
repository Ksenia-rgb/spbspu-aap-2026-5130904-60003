#include <iostream>
#include <fstream>
#include <string>
#include <climits>
#include <stdexcept>
#include <new>
#include "matrix.hpp"
#include "variants.hpp"

int main(int argc, char* argv[])
{
  const bool check = khaustov::checkParameters(argc, argv);
  if (!check) {
    return 1;
  }

  std::ifstream input_file(argv[2]);
  const bool check_input = khaustov::checkFile(input_file);
  if (!check_input) {
    return 2;
  }

  if (input_file.peek() == std::ifstream::traits_type::eof()) {
    std::cerr << "ERROR: input file is empty\n";
    return 2;
  }

  int rows = 0, cols = 0;
  long long max_sum = LLONG_MIN;
  try {
    if (std::string(argv[1]) == "1") {
      int matrix[khaustov::MAX_SIZE][khaustov::MAX_SIZE] = {};
      khaustov::assembleArrayOnTheStack(input_file, matrix, rows, cols);
      khaustov::maxSumSdg(matrix, rows, cols, max_sum);
    } else if (std::string(argv[1]) == "2") {
      int** const matrix = khaustov::assembleArrayInTheFreeStore(input_file, rows, cols);
      khaustov::maxSumSdg(matrix, rows, cols, max_sum);
      khaustov::freeMatrix(matrix, rows);
    }
  } catch (const std::bad_alloc& e) {
    std::cerr << "Error: memory allocation failed\n";
    return 2;
  } catch (const std::invalid_argument& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  } catch (const std::out_of_range& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  std::ofstream output_file(argv[3]);
  const bool check_output = khaustov::checkFile(output_file);
  if (!check_output) {
    return 2;
  }

  output_file << max_sum << "\n";

  input_file.close();
  output_file.close();
  return 0;
}
