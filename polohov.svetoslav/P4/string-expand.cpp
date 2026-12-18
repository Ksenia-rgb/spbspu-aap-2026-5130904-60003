#include "string-tools.hpp"
#include <limits>
#include <new>

void polohov::expandArray(char *&array, long long curr_size, long long &capacity)
{
  if (capacity > std::numeric_limits< long long >::max() / 2)
  {
    throw std::bad_alloc();
  }

  const long long new_capacity = capacity * 2;
  char *const expanded = new char[new_capacity];

  for (long long i = 0; i < curr_size; ++i)
  {
    expanded[i] = array[i];
  }

  delete[] array;
  array = expanded;
  capacity = new_capacity;
}
