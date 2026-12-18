#include "variants.hpp"

int andreikovets::findMaxSeqRowNum(const int* const* matrix, int rows, int cols)
{
  int cur_len = 1, max_len = 0, row_num = 0;
  for (int i = 0; i < rows; i++)
  {
    cur_len = 1;
    for (int j = 0; j < cols; j++)
    {
      if (j > 0)
      {
        if (matrix[i][j] == matrix[i][j - 1])
        {
          cur_len++;
        }
        else
        {
          if (cur_len > max_len)
          {
            max_len = cur_len;
            row_num = i + 1;
          }
          cur_len = 1;
        }
      }
    }
    if (cur_len > max_len)
    {
      max_len = cur_len;
      row_num = i + 1;
    }
  }
  return row_num;
}

int andreikovets::findMaxSeqRowNum(const int matrix[][max_size], int rows, int cols)
{
  int cur_len = 1, max_len = 0, row_num = 0;
  for (int i = 0; i < rows; i++)
  {
    cur_len = 1;
    for (int j = 0; j < cols; j++)
    {
      if (j > 0)
      {
        if (matrix[i][j] == matrix[i][j - 1])
        {
          cur_len++;
        }
        else
        {
          if (cur_len > max_len)
          {
            max_len = cur_len;
            row_num = i + 1;
          }
          cur_len = 1;
        }
      }
    }
    if (cur_len > max_len)
    {
      max_len = cur_len;
      row_num = i + 1;
    }
  }
  return row_num;
}
