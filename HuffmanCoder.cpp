/*
 *  HuffmanCoder.cpp
 *  Carter Ng-Yu
 *  3/27/25
 *
 *  CS 15 Proj03 Zap
 *
 *  Implements the HuffmanCoder.h interface
 */

#include <string>
#include <iostream>
#include <sstream>
#include <fstream>
#include <exception>
#include <utility>
#include <unordered_map>

#include "HuffmanCoder.h"

using namespace std;

/*
 * name:      encoder( )
 * purpose:   To encode the provided input file into binary and saving the 
 *            binary and the serialized Huffman tree to the output file.
 * arguments: a constant reference to a string with the name of the input file,
 *            a constant reference to a string with the name of the output file
 * returns:   none
 * effects:   Output file is updated with binary and Huffman tree, private
 *            member variables of root, frequencyChart, and codeChart are 
 *            updated with data to help encode the text. Message is printed to
 *            cout detailing how many bits were used to encode the given text.
 */
void HuffmanCoder::encoder(const std::string &inputFile, 
                           const std::string &outputFile) {
    ifstream instream;
    openFile(instream, inputFile);
    //If Input File is empty, cout error message and return
    if (instream.peek() == EOF) {
        cout << inputFile << " is empty and cannot be compressed.\n";
        return;
    }
    //Create the Frequency Chart and Construct Huffman Tree
    countFreqs(instream);
    root = buildTree();
    //Generate Character Codes, catching edge case for only 1 node in the tree
    if (root->is_leaf()) {
        codeChart.insert({root->get_val(), 0});
    } else {
        string code = "";
        generateCodes(root, &code);
    }
    //Reset the inputfile to be read again and Encode input into Binary
    instream.close();
    openFile(instream, inputFile);
    string binaryOutput = encodeBinary(instream);
    //Save Binary and Serialized Tree to the Output File
    string serial = serializeTree(root);
    writeZapFile(outputFile, serial, binaryOutput);
    cout << "Success! Encoded given text using " << binaryOutput.size();
    cout << " bits.\n";
    instream.close();
}

void HuffmanCoder::decoder(const std::string &inputFile, 
                           const std::string &outputFile) {
    //Read the input file, getting the Binary and the Serialized Tree
    pair readFile = readZapFile(inputFile);
    root = deserializeTree(readFile.first);
    
    //Decode Binary, catching edge case for only 1 node in the tree
    string decodedText = "";
    if (root->is_leaf()) {
        for (size_t i = 0; i < readFile.second.size(); i++) {
            decodedText += root->get_val();
        }
    } else {
        decodedText = decodeBinary(root, readFile.second);
    }

    //Save decoded binary to the output file
    ofstream outstream;
    openFile(outstream, outputFile);
    outstream << decodedText;
    outstream.close();
}

/*
 * name:      default destructor( )
 * purpose:   To free up the memory that is allocated for the Huffman tree on
 *            the heap.
 * arguments: none
 * returns:   none
 * effects:   Frees up the memory that is allocated for the Huffman tree by 
 *            deleting every node in the tree.
 */
HuffmanCoder::~HuffmanCoder() {
    deleteHuffmanTree(root);
    root = nullptr;
}

/*
 * name:      countFreqs( )
 * purpose:   Counts the frequency of every character in the provided input
 *            text file, updating the frequencyChart (unordered_map).
 * arguments: a reference to an istream from the input text file.
 * returns:   none
 * effects:   Updates the frequencyChart with the frequency of each character
 *            in the provided text file. Reads through the whole input file.
 */
void HuffmanCoder::countFreqs(std::istream &text) {
    char curr = '\0';
    bool charExist = false;
    //Loop through the text file
    while (text.get(curr)) {
        charExist = false;
        //Loop through the map, checking if it has the current character, 
        //incrementing the frequency if it does
        for (auto it = frequencyChart.begin(); it != frequencyChart.end(); 
             ++it) {
            if (it->first == curr) {
                it->second++;
                charExist = true;
            }
        }
        //If the map did not have the chracter, add the character to the map
        if (not charExist) {
            frequencyChart.insert({curr, 1});
        }
    }
}

/*
 * name:      buildTree( )
 * purpose:   Constructs a Huffman tree using the frequencies of every
 *            character from the provided input text file.
 * arguments: none
 * returns:   A pointer to a HuffmanTreeNode that represents the root of the
 *            Huffman tree
 * effects:   Updates the root pointer to point to the Huffman tree, creates 
 *            many HuffmanTreeNodes on the heap.
 */
HuffmanTreeNode *HuffmanCoder::buildTree() {
    //create a min priority queue of HuffmanTree Nodes
    priority_queue<HuffmanTreeNode *, vector<HuffmanTreeNode *>, 
                   NodeComparator> my_pq;
    //Loop through the map, creating nodes on the heap and adding them to the 
    //priority queue
    for (auto it = frequencyChart.begin(); it != frequencyChart.end(); ++it) {
        HuffmanTreeNode *curr = new HuffmanTreeNode(it->first, it->second);
        my_pq.push(curr);
    }

    //Loop through PQ until there is only the root of the tree left
    while (my_pq.size() != 1) {
        //Pop the top two minimum nodes off the priority queue
        HuffmanTreeNode *one = my_pq.top();
        my_pq.pop();
        HuffmanTreeNode *two = my_pq.top();
        my_pq.pop();
        //Create an internal node with the combined frequencies
        int frequency = one->get_freq() + two->get_freq();
        HuffmanTreeNode *curr = new HuffmanTreeNode(frequency, two, one);
        //Push internal node back into the priority queue
        my_pq.push(curr);
    }
    return my_pq.top();
}

/*
 * name:      generateCodes( )
 * purpose:   Reads the Huffman tree and generates encodings for each 
 *            character, storing them in the codeChart
 * arguments: A pointer to a HuffmanTreeNode that represents the root of the
 *            Huffman tree, a pointer to a string that represents the encodings
 *            of each character.
 * returns:   none
 * effects:   Updates the codeChart (unordered_map) with every character
 *            encoding
 */
void HuffmanCoder::generateCodes(HuffmanTreeNode *curr, string *code) {
    //If we reach past a leaf, return and pop the last added traversal from the
    //code
    if (curr == nullptr) {
        if (not code->empty()) {
            code->pop_back();
        }
        return;
    }
    //If we are at a leaf, insert a new encoding into the chart and pop the 
    //last added traversal
    if (curr->is_leaf()) {
        codeChart.insert({curr->get_val(), *code});
        code->pop_back();
    //If we are at an internal node, add 0 to the code and traverse/recurse 
    //left, then add 1 to the code and traverse/recurse right, then pop the 
    //last traversal
    } else if (curr->get_val() == '\0') {
        code->append("0");
        generateCodes(curr->get_left(), code);
        code->append("1");
        generateCodes(curr->get_right(), code);
        code->pop_back();
    }
}

/*
 * name:      encodeBinary( )
 * purpose:   Reads through the input text file, encoding each character (using
 *            the codeChart) into binary and saving it into a string variable.
 * arguments: a reference to an istream from the input text file.
 * returns:   A string that holds the encoded binary of the input file.
 * effects:   Reads through the whole input file.
 */
std::string HuffmanCoder::encodeBinary(std::istream &text) {
    string encodedOutput = "";
    char curr = '\0';
    while (text.get(curr)) {
        encodedOutput += codeChart.at(curr);
    }
    return encodedOutput;
}

/*
 * name:      serializeTree( )
 * purpose:   Serializes the Huffman tree, storing it in a string variable for
 *            later use/reconstruction
 * arguments: a pointer to a HuffmanTreeNode that represents the root of the
 *            Huffman tree
 * returns:   A string that holds the serialized Huffman tree
 * effects:   none
 */
string HuffmanCoder::serializeTree(HuffmanTreeNode *curr) {
    //If the Node is nullptr, end the recursion, adding nothing to the string
    if (curr == nullptr) {
        return "";
    }
    //If the Node is a leaf, end the recursion, adding L and the Node's value
    //to the Serialized Tree string
    if (curr->is_leaf()) {
        string output = "L";
        return output += curr->get_val();
    //If the Node is an internal node, recurse the left and right subtrees,
    //adding any found Nodes to the Serialized Tree string
    } else {
        string output = "I";
        output += serializeTree(curr->get_left());
        output += serializeTree(curr->get_right());
        return output;
    }
}

/*
 * name:      deserializeTree( )
 * purpose:   Deserializes a serialized Huffman tree, reconstructing the tree
 * arguments: A constant reference to a string representing the serialized 
 *            Huffman tree
 * returns:   A pointer to a HuffmanTreeNode that represents the root of the 
 *            new tree.
 * effects:   Creates many new nodes on the heap
 */
HuffmanTreeNode *HuffmanCoder::deserializeTree(const std::string &s) {
    //If there is nothing to deserialize, return nullptr
    if (s.empty()) {
        return nullptr;
    }
    string input = s;
    return deserializeHelper(&input);
}

/*
 * name:      deserializeHelper( )
 * purpose:   Helper function to deserialize a serialized Huffman tree, 
 *            reconstructing the tree
 * arguments: A pointer to a string that represents the serialized Huffman tree
 * returns:   A pointer to a HuffmanTreeNode that represents the root of the 
 *            new tree.
 * effects:   Creates many new nodes on the heap
 */
HuffmanTreeNode *HuffmanCoder::deserializeHelper(string *s) {
    //Read the first character of the serialized tree string
    char curr = s->at(0);
    //If the Node is a Leaf
    if (curr == 'L') {
        curr = s->at(1);
        //Create a Node from the Leaf value
        HuffmanTreeNode *newNode = new HuffmanTreeNode(curr);
        //Set/Read the serialized tree string to the next character
        *s = s->substr(2);
        return newNode;
    //If the Node is an Internal Node
    } else {
        HuffmanTreeNode *newNode = new HuffmanTreeNode('\0');
        //Set/Read the serialized tree string to the next character
        *s = s->substr(1);
        //Set Left Pointer to the Next Node/Left Subtree
        newNode->set_left(deserializeHelper(s));
        //Set Right Pointer to the Right Subtree
        newNode->set_right(deserializeHelper(s));
        return newNode;
    }
}

/*
 * name:      decodeBinary( )
 * purpose:   Read the input Binary text and decode it into normal text, if the
 *            binary text file does not match the Huffman tree, throw a 
 *            runtime_error
 * arguments: A pointer to a HuffmanTreeNode representing the root of the tree,
 *            a reference to a string that represents the binary data from the
 *            input file
 * returns:   A string representing the decoded binary text
 * effects:   none
 */
string HuffmanCoder::decodeBinary(HuffmanTreeNode *curr, string &text) {
    string decoded = "";
    size_t position = 0;
    while (position < text.size()) {
        //If we are at a leaf, add the value of the leaf to the decoded string,
        //then reset position in the tree to the root for next input
        if (curr->is_leaf()) {
            decoded += string(1, curr->get_val());
            curr = root;
        }
        //Traverse left if input is 0, Traverse right if input is 1
        if (text[position] == '0') {
            curr = curr->get_left();
        } else {
            curr = curr->get_right();
        }
        //Increment to the next character of the Binary input
        ++position;
    }
    decoded += string(1, curr->get_val());

    //If we stopped decoding in the middle of the Huffman Tree, throw a 
    //runtime_error because the Binary didn't match our Huffman Tree
    if (not curr->is_leaf()) {
        throw runtime_error("Encoding did not match Huffman tree.");
    }
    return decoded;
}

/*
 * name:      openFile( )
 * purpose:   Opens a provided file and throws a runtime_error if the file is
 *            unable to be opened
 * arguments: A stream to the provided file, and a string representing the name
 *            of the file
 * returns:   none
 * effects:   Opens the file or throws a runtime_error
 */
template<typename streamtype>
void HuffmanCoder::openFile(streamtype &stream, string fileName) {
    stream.open(fileName);
    if (not stream.is_open()) {
        throw runtime_error("Unable to open file " + fileName);
    }
}

/*
 * name:      deleteHuffmanTree( )
 * purpose:   Traverses the Huffman Tree, deleting each node from the heap
 * arguments: a pointer to a HuffmanTreeNode that represents the root of the
 *            Huffman tree
 * returns:   none
 * effects:   Deletes the Huffman Tree, freeing up all allocated memory
 */
void HuffmanCoder::deleteHuffmanTree(HuffmanTreeNode *curr) {
    if (curr == nullptr) {
        return;
    }
    deleteHuffmanTree(curr->get_left());
    deleteHuffmanTree(curr->get_right());
    delete curr;
}