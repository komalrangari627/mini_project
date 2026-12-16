
#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
using namespace std;

bool compressFile(const string& inputFile,
                  const string& compressedFile);

bool decompressFile(const string& compressedFile,
                    const string& outputFile);

#endif
