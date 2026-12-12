#include "variants.hpp"

void ivanova::spiralFromLeftBottom(int** matrix, int rows, int cols)
{
  int top = 0;
  int bottom = rows - 1;
  int left = 0;
  int right = cols - 1;
  int count = 1;

  while (top <= bottom && left <= right)
  {
    for (int i = bottom; i >= top; i--)
    {
      matrix[i][left] -= count;
      count++;
    }
    left++;

    if (left <= right)
    {
      for (int j = left; j <= right; j++)
      {
        matrix[top][j] -= count;
        count++;
      }
      top++;
    }

    if (top <= bottom)
    {
      for (int i = top; i <= bottom; i++)
      {
        matrix[i][right] -= count;
        count++;
      }
      right--;
    }

    if (left <= right && top <= bottom)
    {
      for (int j = right; j >= left; j--)
      {
        matrix[bottom][j] -= count;
        count++;
      }
      bottom--;
    }
  }
}
