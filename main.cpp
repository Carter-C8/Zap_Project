/*
 *  main.cpp
 *  Carter Ng-Yu
 *  3/27/25
 *
 *  CS 15 Proj03 Zap
 * 
 * The purpose of the Zap project is to create a compression program that will
 * be used for compressing and decompressing text files using the Huffman
 * coding algorithm. Zap will be called from the command line with either the
 * command "zap" or "unzap" and will take input from a provided text file, and
 * save the data output to a provided output file. When "zap" is used, the 
 * provided input text file will be encoded to binary, and the binary and 
 * serialized version of the Huffman tree will be saved to the output file.
 * When "unzap" is used, the provided ipnut text file will be decoded from
 * binary using the provided serialized Huffman tree, and the decoded text will
 * be saved to the output file. 
 */

#include <iostream>
#include <fstream>
#include <string>

#include "HuffmanTreeNode.h"
#include "HuffmanCoder.h"

using namespace std;

void abort();

/*
 * name:      main( )
 * purpose:   Check the command line for the right format, printing an error to
 *            cerr if the format is wrong. Calls either the encoder or the 
 *            decoder function depending on the provided command, encoding or
 *            decoding the input file into the output file.
 * arguments: an integer argc representing the amount of command line
 *            arguements, an array of character pointers to each element on the
 *            command line.
 * returns:   the integer 0
 * effects:   Creates a HuffmanCoder object and encodes or decodes the input
 *            file, reading through it, and writing output data into the output 
 *            file.
 */
int main(int argc, char *argv[]) {
    //Checking if the command line is correct
    if ((not (argc == 4)) or ((string(argv[1]) != "zap") and 
                              (string(argv[1]) != "unzap"))) {
        abort();
    } else {
        HuffmanCoder coder;
        if (string(argv[1]) == "zap") {
            coder.encoder(argv[2], argv[3]);
        } else {
            coder.decoder(argv[2], argv[3]);
        }
    }
    return 0;
}

/*
 * name:      abort( )
 * purpose:   Print an error message and terminate the program
 * arguments: none
 * returns:   none
 * effects:   Prints the error message and terminates the program
 */
void abort() {
    cerr << "Usage: ./zap [zap | unzap] inputFile outputFile" << endl;
    exit(EXIT_FAILURE);
}

