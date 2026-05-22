#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

#include "crypto_engine.h"
#include "file_ops.h"
#include "matrix_ops.h"

using namespace std;

int main(int argc, char *argv[]) {
  // Argumets are sefl explanotory, last one is mode
  if (argc < 4) {
    cerr << "Usage: ./encryptor <input_path> <output_path> <mode: 0=Encrypt, "
            "1=Decrypt, 2=Glitched Decrypt>"
         << endl;
    return 1;
  }

  string inputPath = argv[1];
  string outputPath = argv[2];
  int mode = stoi(argv[3]);

  // Encryption key matrix
  vector<vector<int>> key = {{5, 1}, {2, 3}};
  // Open file to encrypt
  vector<uint8_t> myData = loadFile(inputPath);
  if (myData.empty())
    return 1;

  int detKey = calcDet(key);

  if (detKey % 2 == 0) {
    cout << "The determinant of the key is even hence it cannot be inverted or "
            "decrypted\n";
    // This is because det should be comprime with 256, and 256's only prime
    // factor is 2 therefore it must be prime
    return 1;
  }

  vector<uint8_t> resultData;

  if (mode == 0) {
    cout << "Encrypting..." << inputPath << "...\n";
    resultData = encrypt(myData, 2, key, false);
  } else if (mode == 1) {
    cout << "Decrypting..." << inputPath << " cleanly...\n";
    vector<vector<int>> invKey = inverseMatrix(key, detKey);
    resultData = encrypt(myData, 2, invKey, false);
  } else if (mode == 2) {
    cout << "Decrypting..." << inputPath << " with glitch effects!\n";
    vector<vector<int>> invKey = inverseMatrix(key, detKey);
    resultData = encrypt(myData, 2, invKey, true);
  } else {
    cerr << "Error: Unknown mode selected." << endl;
    return 1;
  }

  saveFile(outputPath, resultData);
  cout << "Sucess, saved output to: " << outputPath << "\n";

  return 0;
}
