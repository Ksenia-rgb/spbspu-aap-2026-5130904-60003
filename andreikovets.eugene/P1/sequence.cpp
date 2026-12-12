#include "sequence.hpp"

#include <iostream>
#include <stdexcept>

void andreikovets::readAndCalcSeq(long long& count_more_prev, long long& max_len)
{
  int cur = 0;
  int prev = 0;
  long long cur_len = 1;

  while (std::cin >> cur && cur != 0)
  {
    if (prev)
    {
      if (cur > prev)
      {
        count_more_prev += 1;
      }
      if (cur == prev)
      {
        cur_len += 1;
      }
      else
      {
        if (max_len < cur_len)
        {
          max_len = cur_len;
        }
        cur_len = 1;
      }
    }
    prev = cur;
  }
  if (max_len < cur_len)
  {
    max_len = cur_len;
  }

  if (!std::cin)
  {
    throw std::runtime_error("Wrong input");
  }
}
