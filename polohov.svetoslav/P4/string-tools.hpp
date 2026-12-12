#ifndef STRING_TOOLS_HPP
#define STRING_TOOLS_HPP

namespace polohov
{
  char *getString(long long &curr_size);
  void expandArray(char *&array, long long curr_size, long long &capacity);
  int replaceSymbol(const char *str, char *res, char old_char, char new_char);
  int findSame(const char *old_str, const char *new_str);
}

#endif
