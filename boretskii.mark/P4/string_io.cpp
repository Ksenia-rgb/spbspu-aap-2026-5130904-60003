#include "string_io.hpp"
#include <iostream>

namespace boretskii
{
  bool readString(char* buffer, size_t size)
  {
    std::cin.getline(buffer, size);
    return !std::cin.fail();
  }
}
