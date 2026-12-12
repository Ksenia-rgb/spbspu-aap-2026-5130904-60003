#include "string-tools.hpp"

int polohov::replaceSymbol(const char *str, char *res, char old_char, char new_char)
{
  if (str == nullptr || res == nullptr)
  {
    return 1;
  }

  long long i = 0;
  for (; str[i] != '\0'; ++i)
  {
    res[i] = (str[i] == old_char) ? new_char : str[i];
  }

  res[i] = '\0';
  return 0;
}

int polohov::findSame(const char *old_str, const char *new_str)
{
  if (old_str == nullptr || new_str == nullptr)
  {
    return 1;
  }

  for (long long i = 0; old_str[i] != '\0'; ++i)
  {
    for (long long j = 0; new_str[j] != '\0'; ++j)
    {
      if (old_str[i] == new_str[j])
      {
        return 2;
      }
    }
  }

  return 0;
}
