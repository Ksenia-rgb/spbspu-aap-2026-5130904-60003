#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <fstream>

int **allocateMatrix(int rows, int cols);
int readMatrix(std::ifstream &input_file, int **const matrix, int rows, int cols);
void deleteMatrix(int **const matrix, int rows);
int findLongestRow(int **const matrix, int rows, int cols);

#endif
