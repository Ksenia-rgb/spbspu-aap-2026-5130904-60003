#include "read_string.hpp"
#include <iostream>
#include "array_utils.hpp"

char* ivanova::readStr()
{
  const size_t initialCapacity = 8;
  size_t capacity = initialCapacity;
  size_t length = 0;

  char* str = new char[capacity]{};
  char ch = 0;

  while ((ch = std::cin.get()) != '\n' && ch != EOF)
  {
    if (length + 1 >= capacity)
    {
      const size_t newCapacity = capacity * 2;

      str = expandString(str, length, newCapacity);
      capacity = newCapacity;
    }

    str[length] = ch;
    length++;
  }

  str[length] = '\0';
  return str;
}
