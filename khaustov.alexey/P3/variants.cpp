#include "variants.hpp"

void khaustov::maxSumSdg(int matrix[][MAX_SIZE], const int rows, const int cols, long long& max_sum)
{
  const int size = min(cols, rows);
  if (size == 0) {
    max_sum = 0;
    return;
  }

  if (size == 1) {
    max_sum = matrix[0][0];
    return;
  }

  for (int j = 1; j < size; j++) {
    long long sum = 0;
    for (int i = 0, k = j; i < size && k < size; i++, k++) {
      sum += matrix[i][k];
    }
    max_sum = max(max_sum, sum);
  }

  for (int i = 1; i < size; i++) {
    long long sum = 0;
    for (int k = i, j = 0; k < size && j < size; k++, j++) {
      sum += matrix[k][j];
    }
    max_sum = max(max_sum, sum);
  }
}

void khaustov::maxSumSdg(int** matrix, const int rows, const int cols, long long& max_sum)
{
  const int size = min(cols, rows);

  if (size == 0) {
    max_sum = 0;
    return;
  }

  if (size == 1) {
    max_sum = matrix[0][0];
    return;
  }

  for (int j = 1; j < size; j++) {
    long long sum = 0;
    for (int i = 0, k = j; i < size && k < size; i++, k++) {
      sum += matrix[i][k];
    }
    max_sum = max(max_sum, sum);
  }

  for (int i = 1; i < size; i++) {
    long long sum = 0;
    for (int k = i, j = 0; k < size && j < size; k++, j++) {
      sum += matrix[k][j];
    }
    max_sum = max(max_sum, sum);
  }
}
