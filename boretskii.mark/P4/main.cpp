#include <iostream>
#include "string_io.hpp"
#include "string_logic.hpp"

int main()
{
  const size_t max_size = 1024;
  char input_str[max_size];

  if (!boretskii::readString(input_str, max_size))
  {
    std::cerr << "Error reading string\n";
    return 1;
  }

  char res_buffer[max_size];
  const char *const second_string = "ahgvwddc2165";

  std::cout << boretskii::identicalValues(input_str, second_string) << "\n";
  std::cout << boretskii::latTwo(input_str, second_string, res_buffer) << "\n";

  return 0;
}
