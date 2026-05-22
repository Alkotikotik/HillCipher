// File with matrix operation
#include "matrix_ops.h"
#include <vector>

using namespace std;

// det formula for 2x2 matrix is ad-bc
int calcDet(const vector<vector<int>> &mat) {
  int det = mat[0][0] * mat[1][1] - mat[0][1] * mat[1][0];

  return det;
}

// We inverse matrix to decrypt formula is 1/det * Mat(d, -b, -c, a)
vector<vector<int>> inverseMatrix(const vector<vector<int>> &mat, int det) {
  vector<vector<int>> inversedMatrix(2, vector<int>(2));
  // Just is case
  if (det == 0)
    return inversedMatrix;
  int invDet = -1;
  // making sure det is positive and less than 256
  int positiveDet = (det % 256 + 256) % 256;

  // Here is the interesting part, we don't just finding 1/det we need to find
  //  Modular inverse of det formula for which is (det * invDet)%256 = 1
  //  I am just brute-forcing it here bc of low range
  for (int i = 0; i < 256; i++) {
    if ((positiveDet * i) % 256 == 1) {
      invDet = i;
      break;
    }
  }

  inversedMatrix[0][0] = (invDet * mat[1][1]) % 256;
  inversedMatrix[0][1] = (invDet * -mat[0][1]) % 256;
  // It should be [1][0] under here, im just testing corruption
  inversedMatrix[1][0] = (invDet * -mat[1][0]) % 256;
  inversedMatrix[1][1] = (invDet * mat[0][0]) % 256;

  // Making sure it is in range of 0-255 bc usually multiplying positive by
  // Negative gives us negative number
  for (int i = 0; i < 2; ++i)
    for (int j = 0; j < 2; ++j)
      inversedMatrix[i][j] = (inversedMatrix[i][j] + 256) % 256;

  return inversedMatrix;
}
