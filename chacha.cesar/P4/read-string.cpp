#include "read-string.hpp"

#include <cstring>
#include <new>

namespace chacha
{
  const int initial_capacity = 16;

  char* readLine(std::istream& in)
  {
    std::size_t capacity = initial_capacity;
    std::size_t size = 0;
    char* buf = new (std::nothrow) char[capacity];
    if (buf == nullptr)
    {
      return nullptr;
    }
    char c = '\0';
    while (in.get(c) && c != '\n')
    {
      if (size + 1 >= capacity)
      {
        const std::size_t new_capacity = capacity * 2;
        char* const bigger = new (std::nothrow) char[new_capacity];
        if (bigger == nullptr)
        {
          delete[] buf;
          return nullptr;
        }
        std::memcpy(bigger, buf, size);
        delete[] buf;
        buf = bigger;
        capacity = new_capacity;
      }
      buf[size++] = c;
    }
    buf[size] = '\0';
    return buf;
  }
}
