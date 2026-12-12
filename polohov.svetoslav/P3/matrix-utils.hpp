#ifndef MATRIX_UTILS_HPP
#define MATRIX_UTILS_HPP

#include <fstream>

int **allocateMatrix(int rows, int cols);
int readMatrix(std::ifstream &input_file, int **matrix, int rows, int cols);
void deleteMatrix(int **matrix, int rows);
int findLongestRow(int **matrix, int rows, int cols);

#endif
