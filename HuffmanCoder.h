/*
 *  HuffmanCoder.h
 *  Carter Ng-Yu
 *  3/27/25
 *
 *  CS 15 Proj03 Zap
 * 
 * The purpose of this file is to hold the function declarations required to
 * implement the HuffmanCoder class. This class holds the the private member
 * variables of a pointer to the root of a Huffman tree used for decoding and
 * encoding, and an unordered map with the frequency of the characters from the 
 * input file to encode, and another map with the codes for each 
 * character. The functions in this class are mostly used
 * to implement the zap interface and execute either the encoding or decoding
 * of input text files. The encoder function encodes the provided text into 
 * binary and the decoder function decodes the provided text, with both 
 * functions saving the data to their provided output files. The Zap class 
 * represents a compression program that can be used for text files, using 
 * Huffman trees to create character encodings to turn text from or into 
 * binary.
 */

#ifndef _HUFFMAN_CODER
#define _HUFFMAN_CODER

#include <string>
#include <unordered_map>
#include <queue>

#include "HuffmanTreeNode.h"
#include "ZapUtil.h"

using namespace std;

class HuffmanCoder {
   public:
    void encoder(const std::string &inputFile, const std::string &outputFile);
    void decoder(const std::string &inputFile, const std::string &outputFile);
    ~HuffmanCoder();

   private:
   //Private Member Variables:
    HuffmanTreeNode *root = nullptr;
    unordered_map<char, int> frequencyChart;
    unordered_map<char, string> codeChart;

    //Encoder Helper Functions
    void countFreqs(std::istream &text);
    HuffmanTreeNode *buildTree();
    void generateCodes(HuffmanTreeNode *root, string *code);
    string encodeBinary(std::istream &text);
    string serializeTree(HuffmanTreeNode *root);

    //Decoder Helper Functions
    HuffmanTreeNode *deserializeTree(const std::string &s);
    HuffmanTreeNode *deserializeHelper(string *s);
    string decodeBinary(HuffmanTreeNode *curr, string &text);
    
    //File I/O and Destructor Helper Function
    template<typename streamtype>
    void openFile(streamtype &stream, string fileName);
    void deleteHuffmanTree(HuffmanTreeNode *root);
};

#endif