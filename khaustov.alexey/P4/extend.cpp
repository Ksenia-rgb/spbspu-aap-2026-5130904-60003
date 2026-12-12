#include "extend.hpp"

char* khaustov::extend(const char* old, size_t size, size_t new_capacity)
{
  char* const new_string = new char[new_capacity];
  for (size_t i = 0; i < size; i++) {
    new_string[i] = old[i];
  }
  return new_string;
}
