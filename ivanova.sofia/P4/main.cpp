#include <cstring>
#include <iostream>

#include "array_utils.hpp"
#include "read_string.hpp"
#include "string_functions.hpp"

int main()
{
  char *input = nullptr;
  char *result1 = nullptr;
  char *result2 = nullptr;

  try
  {
    input = ivanova::readStr();
    const size_t length = std::strlen(input);

    if (length == 0)
    {
      std::cerr << "Input is empty\n";
      ivanova::freeStrings(input, result1, result2);
      return 1;
    }

    result1 = new char[length + 1]{};
    result2 = new char[length + 1]{};

    if (ivanova::removeDigits(input, result1, length + 1) != 0)
    {
      ivanova::freeStrings(input, result1, result2);
      std::cerr << "String conversion error\n";
      return 1;
    }

    std::cout << result1 << "\n";

    if (ivanova::convertToLower(input, result2, length + 1) != 0)
    {
      ivanova::freeStrings(input, result1, result2);
      std::cerr << "String conversion error\n";
      return 1;
    }

    std::cout << result2 << "\n";

    ivanova::freeStrings(input, result1, result2);
  }
  catch (const std::bad_alloc &)
  {
    ivanova::freeStrings(input, result1, result2);
    std::cerr << "Memory allocation error\n";
    return 1;
  }
  return 0;
}
