#include "string-functions.hpp"

#include <cctype>

namespace babushkina {
  void deleteDigits(const char *string, size_t size, char *result)
  {
    size_t j = 0;
    for (size_t i = 0; i < size; i++) {
      if (!(std::isdigit(static_cast< unsigned char >(string[i])))) {
        result[j++] = string[i];
      }
    }
    result[j] = '\0';
  }

  void upperToLower(const char *string, size_t size, char *result)
  {
    size_t j = 0;
    for (size_t i = 0; i < size; i++) {
      if (std::isupper(static_cast< unsigned char >(string[i]))) {
        result[j++] = static_cast< char >(tolower(static_cast< unsigned char >(string[i])));
      } else {
        result[j++] = string[i];
      }
    }
    result[j] = '\0';
  }
}
