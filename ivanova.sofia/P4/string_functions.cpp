#include "string_functions.hpp"

#include <cctype>

int ivanova::removeDigits(const char* source, char* destination, size_t size)
{
  if (source == nullptr || destination == nullptr)
  {
    return 1;
  }
  if (size == 0)
  {
    return 2;
  }

  size_t j = 0;

  for (size_t i = 0; source[i] != '\0'; i++)
  {
    if (!std::isdigit(static_cast< unsigned char >(source[i])))
    {
      if (j + 1 >= size)
      {
        return -1;
      }

      destination[j] = source[i];
      j++;
    }
  }

  destination[j] = '\0';
  return 0;
}

int ivanova::convertToLower(const char* source, char* destination, size_t size)
{
  if (source == nullptr || destination == nullptr)
  {
    return 1;
  }
  if (size == 0)
  {
    return 2;
  }

  size_t j = 0;

  for (size_t i = 0; source[i] != '\0'; i++)
  {
    if (j + 1 >= size)
    {
      return -1;
    }

    destination[j] = std::tolower(static_cast< unsigned char >(source[i]));
    j++;
  }

  destination[j] = '\0';
  return 0;
}
