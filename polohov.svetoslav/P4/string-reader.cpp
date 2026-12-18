#include "string-tools.hpp"
#include <iostream>

char *polohov::getString(long long &curr_size)
{
  long long capacity = 10;
  char *str = new char[capacity];
  char ch = '\0';

  try
  {
    while (std::cin.get(ch) && ch != '\n')
    {
      if (curr_size == capacity - 1)
      {
        expandArray(str, curr_size, capacity);
      }

      str[curr_size++] = ch;
    }
  }
  catch (...)
  {
    delete[] str;
    throw;
  }

  str[curr_size] = '\0';
  return str;
}
