
#include <iostream>
#include <cstring>
#include <new>

#include "read-string.hpp"
#include "strings.hpp"

int main()
{
  char* const input = chacha::readLine(std::cin);

  if (input == nullptr)
  {
    std::cerr << "Error: not enough memory\n";
    return 1;
  }

  if (input[0] == '\0')
  {
    std::cerr << "Error: empty input\n";
    delete[] input;
    return 1;
  }
  const char* const second = "abc ef";

  char* const common = new (std::nothrow) char[std::strlen(input) + 1];
  char* const top = new (std::nothrow) char[4];

  if (common == nullptr || top == nullptr)
  {
    std::cerr << "Error: not enough memory to store the result\n";
    delete[] input;
    delete[] common;
    delete[] top;
    return 1;
  }

  std::cout << chacha::commonSymbols(common, input, second) << "\n";
  std::cout << chacha::frequentTop(top, input) << "\n";

  delete[] input;
  delete[] common;
  delete[] top;
  return 0;
}
