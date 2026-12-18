#include "string_logic.hpp"
#include <cstddef>

namespace boretskii
{
  const size_t max_size_comb = 2048;

  char toLower(char c)
  {
    if (c >= 'A' && c <= 'Z')
    {
      return c - 'A' + 'a';
    }
    return c;
  }

  int identicalValues(const char *first, const char *second)
  {
    for (int i = 0; first[i] != '\0'; i++)
    {
      for (int j = 0; second[j] != '\0'; j++)
      {
        if (first[i] == second[j])
        {
          return 1;
        }
      }
    }
    return 0;
  }

  char *latTwo(const char *first, const char *second, char *result)
  {
    char combined[max_size_comb];
    int index_comb = 0;
    int index_res = 0;

    for (int i = 0; first[i] != '\0'; i++)
    {
      combined[index_comb] = first[i];
      ++index_comb;
    }

    for (int j = 0; second[j] != '\0'; j++)
    {
      combined[index_comb] = second[j];
      ++index_comb;
    }

    combined[index_comb] = '\0';

    for (char letter = 'a'; letter <= 'z'; letter++)
    {
      for (int h = 0; combined[h] != '\0'; h++)
      {
        if (toLower(combined[h]) == letter)
        {
          result[index_res] = letter;
          ++index_res;
          break;
        }
      }
    }

    result[index_res] = '\0';
    return result;
  }
}
