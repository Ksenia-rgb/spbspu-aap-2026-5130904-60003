#include <iostream>
#include <cstring>
#include <new>
#include <stdexcept>
#include "read-string.hpp"
#include "strings.hpp"

int main()
{
  char* input_string = nullptr;
  char* result11 = nullptr;
  char* result12 = nullptr;

  try {
    size_t length = 0;
    input_string = khaustov::readString(std::cin, length);

    if (std::cin.eof() && length == 0) {
      std::cerr << "Error: no input provided\n";
      delete[] input_string;
      return 1;
    }

    result11 = new char[length + 1];
    khaustov::uppToLow(input_string, result11, length);
    std::cout << result11 << '\n';

    const char second[] = "def_";
    const size_t second_length = std::strlen(second);
    result12 = new char[length + second_length + 1];
    khaustov::uniteStrings(input_string, length, second, second_length, result12);
    std::cout << result12 << '\n';
  } catch (const std::bad_alloc&) {
    std::cerr << "Memory error\n";
    delete[] input_string;
    delete[] result11;
    delete[] result12;
    return 1;
  } catch (const std::length_error&) {
    std::cerr << "Too long string\n";
    delete[] input_string;
    delete[] result11;
    delete[] result12;
    return 1;
  }

  delete[] input_string;
  delete[] result11;
  delete[] result12;
  return 0;
}
