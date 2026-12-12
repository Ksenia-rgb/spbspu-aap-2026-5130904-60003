#ifndef ARRAY_UTILS_HPP
#define ARRAY_UTILS_HPP

#include <cstddef>

namespace ivanova
{
  char *expandString(char *str, size_t length, size_t new_capacity);
  void freeStrings(char *first, char *second, char *third);
}

#endif
