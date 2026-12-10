#include "strings.hpp"
#include <cctype>

void khaustov::uppToLow(const char* input, char* result, size_t length)
{
  for (size_t i = 0; i < length; i++) {
    result[i] = std::tolower(static_cast< unsigned char >(input[i]));
  }
  result[length] = '\0';
}

void khaustov::uniteStrings(const char* input,
  size_t length_input,
  const char* second,
  size_t length_second,
  char* result)
{
  size_t min_length = 0;
  if (length_input < length_second) {
    min_length = length_input;
  } else {
    min_length = length_second;
  }
  for (size_t i = 0; i < min_length; i++) {
    result[i * 2] = input[i];
    result[i * 2 + 1] = second[i];
  }

  if (min_length == length_second) {
    for (size_t i = min_length; i < length_input; i++) {
      result[min_length + i] = input[i];
    }
  } else {
    for (size_t i = min_length; i < length_second; i++) {
      result[min_length + i] = second[i];
    }
  }
  result[length_input + length_second] = '\0';
}
