#include "stringfunc.hpp"

#include <cctype>

void andreikovets::deleteLetters(const char* init_str, char* num_str)
{
  int el = 0;
  for (int i = 0; init_str[i] != '\0'; ++i)
  {
    if (!std::isalpha(init_str[i]))
    {
      num_str[el++] = init_str[i];
    }
  }
  num_str[el] = '\0';
}

void andreikovets::replaceSymbol(const char* init_str, char* repl_str, const char target_char, const char repl_char)
{
  int i = 0;
  for (; init_str[i] != '\0'; ++i)
  {
    if (init_str[i] == target_char)
    {
      repl_str[i] = repl_char;
    }
    else
    {
      repl_str[i] = init_str[i];
    }
  }
  repl_str[i] = '\0';
}
