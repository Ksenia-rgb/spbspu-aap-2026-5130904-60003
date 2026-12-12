#include "strings.hpp"
#include <cctype>

void khaustov::uppToLow(const char* input, char* result, size_t length)
{
  for (size_t i = 0; i < length; i++) {
    result[i] = std::tolower(static_cast< unsigned char >(input[i]));
  }
  result[length] = '\0';
}

void khaustov::uniteStrings(const char* input, size_t len_input, const char* second, size_t len_second, char* result)
{
  size_t min_length = 0;
  if (len_input < len_second) {
    min_length = len_input;
  } else {
    min_length = len_second;
  }
  for (size_t i = 0; i < min_length; i++) {
    result[i * 2] = input[i];
    result[i * 2 + 1] = second[i];
  }

  if (min_length == len_second) {
    for (size_t i = min_length; i < len_input; i++) {
      result[min_length + i] = input[i];
    }
  } else {
    for (size_t i = min_length; i < len_second; i++) {
      result[min_length + i] = second[i];
    }
  }
  result[len_input + len_second] = '\0';
}
