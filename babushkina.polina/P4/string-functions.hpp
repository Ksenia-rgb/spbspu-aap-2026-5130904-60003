#ifndef STRING_FUNCTIONS_HPP
#define STRING_FUNCTIONS_HPP

#include <cstddef>

namespace babushkina {
  void deleteDigits(const char *string, size_t size, char *result);
  void upperToLower(const char *string, size_t size, char *result);
}

#endif
