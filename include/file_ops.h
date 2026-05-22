#ifndef FILE_OPS_H
#define FILE_OPS_H

#include <vector>
#include <cstdint>
#include <string>

std::vector<uint8_t> loadFile(const std::string& path);
void saveFile(const std::string& path, const std::vector<uint8_t>& data);

#endif
