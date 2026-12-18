#include "readstring.hpp"

#include <iostream>
#include <stdexcept>

char* andreikovets::readString(size_t& cur_size)
{
  const size_t base_size = 8;
  size_t max_size = base_size;
  char* str = nullptr;
  str = new char[max_size];
  char ch = '\0';
  while (std::cin.get(ch) && ch != '\n')
  {
    if (cur_size + 1 == max_size)
    {
      max_size *= 2;
      char* temp_ptr = nullptr;
      try
      {
        temp_ptr = new char[max_size];
      }
      catch (...)
      {
        delete[] str;
        throw std::runtime_error("Cannot get memory");
      }
      for (size_t i = 0; i < cur_size; ++i)
      {
        temp_ptr[i] = str[i];
      }
      delete[] str;
      str = temp_ptr;
    }
    str[cur_size++] = ch;
  }
  str[cur_size] = '\0';
  return str;
}
