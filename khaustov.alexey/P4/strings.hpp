#ifndef STRINGS_HPP
#define STRINGS_HPP

#include <cstddef>

namespace khaustov {
  void uppToLow(const char* input, char* result, size_t length);
  void uniteStrings(const char* input, size_t length_input, const char* second, size_t length_second, char* result);
}

#endif
