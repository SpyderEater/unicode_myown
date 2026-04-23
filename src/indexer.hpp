#include <fstream>
#include "word_processor.hpp"

class Indexer {
public:
    static void analyze_file(const std::string& path) {
        std::ifstream file(path, std::ios::binary);
        if (!file) return;

        std::vector<unsigned char> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        AnalysisResult res;
        WordProcessor wp;
        size_t offset = 0;

        if (data.size() >= 4 && data[0] == 0xFF && data[1] == 0xFE && data[2] == 0x00 && data[3] == 0x00) {
        } else if (data.size() >= 2 && data[0] == 0xFF && data[1] == 0xFE) {
            wp.process_utf16(data, 2, true, res);
        } else if (data.size() >= 3 && data[0] == 0xEF && data[1] == 0xBB && data[2] == 0xBF) {
            wp.process_utf8(data, 3, res);
        } else {
            wp.process_utf8(data, 0, res);
        }

        print_stats(res);
    }

    static void print_stats(const AnalysisResult& res) {
        std::cout << "Code units: " << res.code_units << "\n";
        std::cout << "Code points: " << res.code_points << "\n";
        std::cout << "Words: " << res.words << "\n";
        std::cout << "Invalid bytes count: " << res.errors.size() << "\n";
        for (const auto& err : res.errors) {
            std::cout << "Error at " << err.first << ": 0x" << std::hex << (int)err.second << std::dec << "\n";
        }
    }
};