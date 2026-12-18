#ifndef DYNAMIC_ARRAY_HPP
#define DYNAMIC_ARRAY_HPP

#include <cstddef>

namespace babushkina {
  char *expandBuffer(char *input, size_t str_len, size_t &buf_size);
}

#endif
