
#include <iostream>
#include "Huffman.h"

using namespace std;

int main() {

    int choice;

    while (true) {

        cout << "                                  \n";
        cout << "MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM\n";
        cout << "    Welcome to File Zipper\n";
        cout << "WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW\n";

        cout << "1. Compress File\n";
        cout << "2. Decompress File\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                cout << "\nCompressing File...\n";

                compressFile("input.txt", "compressed.bin");

                break;

            case 2:
                cout << "\nDecompressing File...\n";

                decompressFile("compressed.bin",
                               "decompressed.txt");

                break;

            case 3:
                cout << "\nExiting File Zipper...\n";
                return 0;

            default:
                cout << "\nInvalid Choice!\n";
        }
    }

    return 0;
}
