#ifndef VARIANTS_HPP
#define VARIANTS_HPP

#include <fstream>

bool processStaticVariant(std::ifstream &input_file, int rows, int cols, int &best_row);
bool processDynamicVariant(std::ifstream &input_file, int rows, int cols, int &best_row);

#endif
