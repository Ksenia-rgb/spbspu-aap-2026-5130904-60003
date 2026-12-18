#ifndef STRING_FUNCTIONS_HPP
#define STRING_FUNCTIONS_HPP

#include <cstddef>

namespace ivanova
{
  int removeDigits(const char* source, char* destination, size_t size);
  int convertToLower(const char* source, char* destination, size_t size);
}

#endif
