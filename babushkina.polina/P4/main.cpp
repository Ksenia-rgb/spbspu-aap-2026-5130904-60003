#include "read-string.hpp"
#include "string-functions.hpp"

#include <iostream>

int main()
{
  char *input = nullptr;
  size_t str_len = 0;
  size_t buf_size = 10;

  try {
    input = new char[buf_size];
    babushkina::readString(input, str_len, buf_size);
  } catch (const std::bad_alloc &) {
    std::cerr << "ERROR: memory allocation failed\n";
    return 1;
  }

  if (std::cin.bad()) {
    std::cerr << "ERROR: input stream error\n";
    delete[] input;
    return 1;
  }
  if (str_len == 0) {
    std::cerr << "ERROR: no input\n";
    delete[] input;
    return 1;
  }
  input[str_len] = '\0';
  char *result1 = nullptr;
  char *result2 = nullptr;
  try {
    result1 = new char[str_len + 1]{};
    result2 = new char[str_len + 1]{};
  } catch (const std::bad_alloc &) {
    std::cerr << "ERROR: memory allocation failed\n";
    delete[] result1;
    delete[] result2;
    delete[] input;
    return 1;
  }

  babushkina::deleteDigits(input, str_len, result1);
  std::cout << result1 << "\n";
  babushkina::upperToLower(input, str_len, result2);
  std::cout << result2 << "\n";
  delete[] result1;
  delete[] result2;
  delete[] input;

  return 0;
}
