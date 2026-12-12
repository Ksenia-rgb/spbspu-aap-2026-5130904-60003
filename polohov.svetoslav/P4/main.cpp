#include "string-tools.hpp"
#include <iostream>
#include <new>

int main()
{
  char *str = nullptr;
  char *res = nullptr;

  try
  {
    long long curr_size = 0;
    str = polohov::getString(curr_size);

    if (curr_size == 0 && std::cin.eof())
    {
      delete[] str;
      str = nullptr;
      std::cerr << "Error: No input provided.\n";
      return 1;
    }

    res = new char[curr_size + 1];

    const char old_char = 'a';
    const char new_char = 'b';

    const int replace_result = polohov::replaceSymbol(str, res, old_char, new_char);
    if (replace_result == 1)
    {
      std::cerr << "Error: Null pointer encountered in replaceSymbol.\n";
      delete[] str;
      delete[] res;
      return 1;
    }

    const int find_result = polohov::findSame(str, "abc");
    if (find_result == 1)
    {
      std::cerr << "Error: Null pointer encountered in findSame.\n";
      delete[] str;
      delete[] res;
      return 1;
    }

    std::cout << res << '\n';
    std::cout << (find_result != 0) << '\n';

    delete[] str;
    delete[] res;
    return 0;
  }
  catch (const std::bad_alloc &error)
  {
    delete[] str;
    delete[] res;
    std::cerr << "Memory allocation failed: " << error.what() << '\n';
    return 1;
  }
}
