#ifndef EXTEND_HPP
#define EXTEND_HPP

#include <cstddef>

namespace khaustov {
  char* extend(const char* old, size_t size, size_t new_capacity);
}

#endif
