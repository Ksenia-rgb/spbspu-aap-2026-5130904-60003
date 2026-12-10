#include "read-string.hpp"
#include <istream>
#include <limits>
#include <stdexcept>
#include "extend.hpp"

char* khaustov::readString(std::istream& in, size_t& length)
{
  const size_t initial_capacity = 16;
  size_t capacity = initial_capacity;
  char* str = new char[capacity];
  length = 0;

  char symbol = '\0';
  while (in.get(symbol) && symbol != '\n') {
    if (length + 1 >= capacity) {
      if (capacity > std::numeric_limits< size_t >::max() / 2) {
        delete[] str;
        throw std::length_error("Too long string");
      }
      const size_t new_capacity = capacity * 2;
      char* new_str = nullptr;
      try {
        new_str = extend(str, length, new_capacity);
      } catch (...) {
        delete[] str;
        throw;
      }
      delete[] str;
      str = new_str;
      capacity = new_capacity;
    }
    str[length++] = symbol;
  }
  str[length] = '\0';
  return str;
}
