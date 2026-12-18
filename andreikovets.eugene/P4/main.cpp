#include <iostream>
#include <stdexcept>

#include "readstring.hpp"
#include "stringfunc.hpp"

int main()
{
  char* init_string = nullptr;
  char* num_string = nullptr;
  char* replace_string = nullptr;
  size_t size = 0;
  try
  {
    init_string = andreikovets::readString(size);
    if (size == 0)
    {
      throw std::logic_error("Empty input");
    }
    num_string = new char[size + 1];
    replace_string = new char[size + 1];
    andreikovets::deleteLetters(init_string, num_string);
    std::cout << num_string << "\n";
    andreikovets::replaceSymbol(init_string, replace_string, 'a', 'b');
    std::cout << replace_string << "\n";
  }
  catch (const std::exception& e)
  {
    delete[] init_string;
    delete[] num_string;
    delete[] replace_string;
    std::cerr << "ERROR: " << e.what() << "\n";
    return 1;
  }
  delete[] num_string;
  delete[] init_string;
  delete[] replace_string;
  return 0;
}
