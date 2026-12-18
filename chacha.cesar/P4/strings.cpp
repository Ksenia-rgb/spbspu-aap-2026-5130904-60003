#include "strings.hpp"

#include <cctype>
#include <cstddef>
#include <cstring>

namespace chacha
{
  const int alphabet_size = 256;

  char* commonSymbols(char* dest, const char* first, const char* second)
  {
    std::size_t n = 0;
    for (const char* p = first; *p != '\0'; ++p)
    {
      if (std::strchr(second, *p) == nullptr)
      {
        continue;
      }
      dest[n] = '\0';
      if (std::strchr(dest, *p) == nullptr)
      {
        dest[n++] = *p;
      }
    }
    dest[n] = '\0';
    return dest;
  }

  char* frequentTop(char* dest, const char* src)
  {
    std::size_t counts[alphabet_size] = {};
    int chosen[alphabet_size] = {};

    for (const char* p = src; *p != '\0'; ++p)
    {
      const unsigned char c = static_cast< unsigned char >(*p);
      if (!std::isspace(c))
      {
        ++counts[c];
      }
    }

    for (int step = 0; step < 3; ++step)
    {
      std::size_t best = 0;
      std::size_t best_count = 0;
      for (std::size_t i = 0; i < alphabet_size; ++i)
      {
        if (counts[i] > best_count)
        {
          best_count = counts[i];
          best = i;
        }
      }
      if (best_count == 0)
      {
        break;
      }
      chosen[best] = 1;
      counts[best] = 0;
    }

    std::size_t n = 0;
    for (std::size_t i = 0; i < alphabet_size; ++i)
    {
      if (chosen[i])
      {
        dest[n++] = static_cast< char >(i);
      }
    }
    dest[n] = '\0';
    return dest;
  }
}
