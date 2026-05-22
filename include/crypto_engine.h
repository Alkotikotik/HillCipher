#ifndef CRYPTO_ENGINE_H
#define CRYPTO_ENGINE_H

#include <vector>
#include <cstdint>

// Declaration for the core cipher loop
std::vector<uint8_t> encrypt(std::vector<uint8_t>& data, int matrixSize, std::vector<std::vector<int>> key, bool corrupt);

#endif
