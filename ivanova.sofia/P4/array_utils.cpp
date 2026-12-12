#include "array_utils.hpp"
#include <cstring>
#include <new>

char* ivanova::expandString(char* str, size_t length, size_t newCapacity)
{
  try
  {
    char* const newStr = new char[newCapacity]{};

    std::memcpy(newStr, str, length);

    delete[] str;
    return newStr;
  }
  catch (const std::bad_alloc &)
  {
    delete[] str;
    throw;
  }
}

void ivanova::freeStrings(char* first, char* second, char* third)
{
  delete[] first;
  delete[] second;
  delete[] third;
}
