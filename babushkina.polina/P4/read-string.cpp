#include "read-string.hpp"
#include "dynamic-array.hpp"

#include <iostream>

namespace babushkina {
  void readString(char *&input, size_t &str_len, size_t &buf_size)
  {
    char ch = '\0';
    while (std::cin.get(ch) && ch != '\n') {
      if (str_len + 1 >= buf_size) {
        char * const tmp_buf = expandBuffer(input, str_len, buf_size);
        delete[] input;
        input = tmp_buf;
      }
      input[str_len++] = ch;
    }
  }
}
