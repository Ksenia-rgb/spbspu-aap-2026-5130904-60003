#include <iostream>
#include <cstring>
#include <cctype>

namespace zvetkov
{
  char* pwie()
  {
    int pwie_size = 0;
    int value = 10;
    char* pwie = new char[value];
    char symbol = '\0';

    while ((std::cin.get(symbol)) && (symbol != '\n'))
    {
      if (pwie_size >= value - 1)
      {
        value *= 2;
        char* const new_pwie = new char[value];

        for (int i = 0; i < pwie_size; i++)
        {
          new_pwie[i] = pwie[i];
        }

        delete[] pwie;
        pwie = new_pwie;
      }

      pwie[pwie_size] = symbol;
      pwie_size++;
    }

    if (pwie_size == 0)
    {
      delete[] pwie;
      throw std::runtime_error("What? Cat got your tongue?");
    }

    pwie[pwie_size] = '\0';
    return pwie;
  }

  void replaceSymbol(const char* input_string, char* output_string, char from, char to)
  {
    for (int i = 0; input_string[i] != '\0'; i++)
    {
      if (input_string[i] == from)
      {
        output_string[i] = to;
      }
      else
      {
        output_string[i] = input_string[i];
      }
    }

    output_string[strlen(input_string)] = '\0';
  }

  int found(const char* input_string, const char* template_string)
  {
    for (int i = 0; input_string[i] != '\0'; i++)
    {
      for (int j = 0; template_string[j] != '\0'; j++)
      {
        if (input_string[i] == template_string[j])
        {
          return 1;
        }
      }
    }

    return 0;
  }
}

int main()
{
  char* input_string = nullptr;
  char* output_string = nullptr;

  try
  {
    input_string = zvetkov::pwie();
    const char* const template_string = "abs";
    output_string = new char[std::strlen(input_string) + 1];

    zvetkov::replaceSymbol(input_string, output_string, 'c', 'b');
    std::cout << output_string << "\n";

    const int result = zvetkov::found(input_string, template_string);
    std::cout << result << "\n";
  }
  catch (const std::bad_alloc&)
  {
    delete[] input_string;
    delete[] output_string;

    std::cerr << "No memory?\n";

    return 1;
  }
  catch (const std::exception& e)
  {
    delete[] input_string;
    delete[] output_string;

    std::cerr << e.what() << "\n";

    return 1;
  }

  delete[] input_string;
  delete[] output_string;

  return 0;
}
