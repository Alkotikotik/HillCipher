// File operations like loadFile and saveFile
#include "file_ops.h"
#include <fstream>
#include <iostream>

// ngl just found this function and copyied it
std::vector<uint8_t> loadFile(const std::string &path) {
  // first we open file and move pointer to the end of a file
  std::ifstream file(path, std::ios::binary | std::ios::ate);
  if (!file.is_open()) {
    std::cerr << "Error: Could not open file at " << path << std::endl;
    return {};
  }

  // bc pointer is at the end of a file its position is basically file's lenght
  size_t size = file.tellg();
  // now return pointer to the start
  file.seekg(0, std::ios::beg);

  // prepare buffer and put file in there
  std::vector<uint8_t> buffer(size);
  file.read(reinterpret_cast<char *>(buffer.data()), size);
  return buffer;
}

// Just saves file nothing extraordinary
void saveFile(const std::string &path, const std::vector<uint8_t> &data) {
  std::ofstream file(path, std::ios::binary);
  if (file.is_open()) {
    file.write(reinterpret_cast<const char *>(data.data()), data.size());
    file.close();
  } else {
    std::cerr << "Error: Could not open file for writing!" << std::endl;
  }
}
