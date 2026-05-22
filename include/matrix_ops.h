#ifndef MATRIX_OPS_H
#define MATRIX_OPS_H

#include <vector>

// Declarations for matrix math
int calcDet(const std::vector<std::vector<int>>& mat);
std::vector<std::vector<int>> inverseMatrix(const std::vector<std::vector<int>>& mat, int det);

#endif
