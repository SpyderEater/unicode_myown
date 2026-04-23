#include <iostream>
#include <chrono>
#include <vector>
#include <algorithm>
#include <fstream>
#include "config_parser.hpp"
#include "indexer.hpp"


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>\n";
        return 1;
    }

    Indexer::analyze_file(argv[1]);

    return 0; 
}