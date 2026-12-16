
#include "Huffman.h"

#include <iostream>
#include <fstream>
#include <queue>
#include <vector>
#include <array>
#include <cstdint>
#include <string>

using namespace std;

// Node of Huffman Binary Tree
struct Node {
    unsigned char ch;
    uint64_t frequency;

    Node* left;
    Node* right;

    Node(unsigned char character, uint64_t freq) {
        ch = character;
        frequency = freq;
        left = nullptr;
        right = nullptr;
    }

    Node(Node* l, Node* r) {
        ch = 0;
        frequency = l->frequency + r->frequency;
        left = l;
        right = r;
    }

    bool isLeaf() const {
        return left == nullptr && right == nullptr;
    }
};

// Priority Queue comparison
struct Compare {
    bool operator()(Node* a, Node* b) const {
        return a->frequency > b->frequency;
    }
};

// Build Huffman Tree
Node* buildTree(const array<uint64_t, 256>& freq) {

    priority_queue<Node*, vector<Node*>, Compare> pq;

    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            pq.push(new Node(
                static_cast<unsigned char>(i), freq[i]
            ));
        }
    }

    if (pq.empty()) {
        return nullptr;
    }

    while (pq.size() > 1) {

        Node* left = pq.top();
        pq.pop();

        Node* right = pq.top();
        pq.pop();

        Node* parent = new Node(left, right);

        pq.push(parent);
    }

    return pq.top();
}

// Generate Huffman Codes
void generateCodes(Node* root, string code,
                   array<string, 256>& codes) {

    if (root == nullptr) {
        return;
    }

    if (root->isLeaf()) {

        codes[root->ch] = code.empty() ? "0" : code;

        return;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

// Delete Binary Tree
void deleteTree(Node* root) {

    if (root == nullptr) {
        return;
    }

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

// Write frequency as 8 bytes
bool writeFrequency(ofstream& out, uint64_t value) {

    for (int i = 0; i < 8; i++) {

        unsigned char byte =
            static_cast<unsigned char>(value & 255);

        out.put(static_cast<char>(byte));

        value >>= 8;
    }

    return static_cast<bool>(out);
}

// Read frequency from 8 bytes
bool readFrequency(ifstream& in, uint64_t& value) {

    value = 0;

    for (int i = 0; i < 8; i++) {

        int byte = in.get();

        if (byte == EOF) {
            return false;
        }

        value |= static_cast<uint64_t>(
            static_cast<unsigned char>(byte)
        ) << (i * 8);
    }

    return true;
}

// Compress File
bool compressFile(const string& inputFile,
                  const string& compressedFile) {

    ifstream in(inputFile, ios::binary);

    if (!in) {
        cout << "Cannot open input file!\n";
        return false;
    }

    vector<unsigned char> data;

    array<uint64_t, 256> freq = {};

    char ch;

    // Read file and count frequency
    while (in.get(ch)) {

        unsigned char c =
            static_cast<unsigned char>(ch);

        data.push_back(c);
        freq[c]++;
    }

    in.close();

    // Build Huffman Tree
    Node* root = buildTree(freq);

    array<string, 256> codes;

    generateCodes(root, "", codes);

    ofstream out(compressedFile, ios::binary);

    if (!out) {
        cout << "Cannot create compressed file!\n";
        deleteTree(root);
        return false;
    }

    // Write file identifier
    out.write("HUF1", 4);

    // Save character frequencies
    for (int i = 0; i < 256; i++) {

        if (!writeFrequency(out, freq[i])) {
            out.close();
            deleteTree(root);
            return false;
        }
    }

    // Write encoded bits
    unsigned char buffer = 0;
    int bitCount = 0;

    for (unsigned char c : data) {

        for (char bit : codes[c]) {

            buffer <<= 1;

            if (bit == '1') {
                buffer |= 1;
            }

            bitCount++;

            if (bitCount == 8) {

                out.put(static_cast<char>(buffer));

                buffer = 0;
                bitCount = 0;
            }
        }
    }

    // Write remaining bits
    if (bitCount > 0) {

        buffer <<= (8 - bitCount);

        out.put(static_cast<char>(buffer));
    }

    bool success = static_cast<bool>(out);

    out.close();

    deleteTree(root);

    if (success) {
        cout << "File compressed successfully!\n";
    }

    return success;
}

// Decompress File
bool decompressFile(const string& compressedFile,
                    const string& outputFile) {

    ifstream in(compressedFile, ios::binary);

    if (!in) {
        cout << "Cannot open compressed file!\n";
        return false;
    }

    // Check file identifier
    char magic[4];

    in.read(magic, 4);

    if (!in || string(magic, 4) != "HUF1") {
        cout << "Invalid compressed file!\n";
        return false;
    }

    array<uint64_t, 256> freq = {};

    uint64_t totalCharacters = 0;

    // Read character frequencies
    for (int i = 0; i < 256; i++) {

        if (!readFrequency(in, freq[i])) {
            cout << "Invalid frequency data!\n";
            return false;
        }

        if (freq[i] > UINT64_MAX - totalCharacters) {
            cout << "Invalid file size information!\n";
            return false;
        }

        totalCharacters += freq[i];
    }

    // Build Huffman Tree
    Node* root = buildTree(freq);

    ofstream out(outputFile, ios::binary);

    if (!out) {
        cout << "Cannot create output file!\n";
        deleteTree(root);
        return false;
    }

    // Empty input file
    if (totalCharacters == 0) {

        out.close();
        in.close();

        deleteTree(root);

        cout << "File decompressed successfully!\n";
        return true;
    }

    // Single character file
    if (root->isLeaf()) {

        for (uint64_t i = 0; i < totalCharacters; i++) {
            out.put(static_cast<char>(root->ch));
        }

    } else {

        Node* current = root;

        uint64_t decoded = 0;

        int byte;

        // Read encoded bits
        while (decoded < totalCharacters &&
               (byte = in.get()) != EOF) {

            unsigned char bits =
                static_cast<unsigned char>(byte);

            for (int i = 7; i >= 0; i--) {

                int bit = (bits >> i) & 1;

                if (bit == 0) {
                    current = current->left;
                } else {
                    current = current->right;
                }

                if (current == nullptr) {
                    cout << "Invalid compressed data!\n";
                    out.close();
                    deleteTree(root);
                    return false;
                }

                if (current->isLeaf()) {

                    out.put(static_cast<char>(current->ch));

                    decoded++;

                    current = root;

                    if (decoded == totalCharacters) {
                        break;
                    }
                }
            }
        }

        if (decoded != totalCharacters) {
            cout << "Compressed file is incomplete!\n";
            out.close();
            deleteTree(root);
            return false;
        }
    }

    bool success = static_cast<bool>(out);

    out.close();
    in.close();

    deleteTree(root);

    if (success) {
        cout << "File decompressed successfully!\n";
    }

    return success;
}
