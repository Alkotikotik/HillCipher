#include "crypto_engine.h"
#include <random>
#include <vector>
using namespace std;

vector<uint8_t> encrypt(std::vector<uint8_t> &data, int matrixSize,
                        vector<vector<int>> key, bool corrupt) {

  // If size of data is not devisible to matrix size it will be kinda broken, so
  // we add filler at the end
  size_t reminder = data.size() % matrixSize;

  if (reminder != 0) {
    size_t fillerNeeded = matrixSize - reminder;
    for (size_t i = 0; i < fillerNeeded; i++)
      data.push_back(0x00);
  }
  // iterate through all data
  for (size_t i = 0; i < data.size(); i += matrixSize) {
    // devide data into block of matrixSize
    vector<int> block(matrixSize);
    for (int j = 0; j < matrixSize; j++)
      block[j] = data[i + j];

    vector<int> encryptedResult(matrixSize, 0);

    // encypt it
    for (int row = 0; row < matrixSize; row++) {
      int sum = 0;
      for (int column = 0; column < matrixSize; column++)
        sum += block[column] * key[row][column];

      data[i + row] = static_cast<uint8_t>(
          sum % 256); //%256 since encryptedResult[row] is probably higher than
                      // 256 so we return it back
    }
  }
  // corruption functoin
  if (corrupt && data.size() > 1024) {
    // generate number numbers in the range of  data.size()
    //  (any value) I chose 750 because it appears to be good compromise between
    //  stability and randomness
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> distrib(data.size() / 750,
                                                  data.size() - 2);

    size_t randa = -1;
    // Applying xor bitwise to random pixels and their neightbors for corruption
    for (size_t i = 0; i < data.size() / 1000; i++) {
      randa = distrib(gen);
      // 0x07 was here
      data[randa] |= 0xC0;

      data[randa + 1] &= 0xF8;
    }
  }
  return data;
}
