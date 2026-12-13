#include "dynamic-array.hpp"

#include <cstring>

namespace babushkina {
  char *expandBuffer(char *input, size_t str_len, size_t &buf_size)
  {
    buf_size += 10;
    char * const tmp_buf = new char[buf_size];
    std::memcpy(tmp_buf, input, str_len);
    tmp_buf[str_len] = '\0';
    return tmp_buf;
  }
}
