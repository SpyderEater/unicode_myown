#include <vector>
#include <string>
#include <iostream>
#include <cstdint>

struct AnalysisResult {
    size_t code_units = 0;
    size_t code_points = 0;
    size_t words = 0;
    std::vector<std::pair<size_t, int>> errors;
};

class WordProcessor {
public:
    bool is_unicode_whitespace(uint32_t cp) {
        return (cp == 0x0020 || cp == 0x0009 || cp == 0x000A || cp == 0x000D || 
                cp == 0x0085 || cp == 0x00A0 || cp == 0x1680 || 
                (cp >= 0x2000 && cp <= 0x200A) || 
                cp == 0x2028 || cp == 0x2029 || cp == 0x202F || cp == 0x205F || cp == 0x3000);
    }

    void process_utf8(const std::vector<unsigned char>& data, size_t start_offset, AnalysisResult& res) {
        bool in_word = false;
        for (size_t i = start_offset; i < data.size(); ) {
            res.code_units++;
            unsigned char c = data[i];
            uint32_t cp = 0;
            size_t len = 0;

            if (c < 0x80) { cp = c; len = 1; }
            else if ((c & 0xE0) == 0xC0) { 
                if (i + 1 < data.size() && (data[i+1] & 0xC0) == 0x80) {
                    cp = ((c & 0x1F) << 6) | (data[i+1] & 0x3F);
                    len = 2;
                }
            } else if ((c & 0xF0) == 0xE0) {
                if (i + 2 < data.size() && (data[i+1] & 0xC0) == 0x80 && (data[i+2] & 0xC0) == 0x80) {
                    cp = ((c & 0x0F) << 12) | ((data[i+1] & 0x3F) << 6) | (data[i+2] & 0x3F);
                    len = 3;
                }
            } else if ((c & 0xF8) == 0xF0) {
                if (i + 3 < data.size() && (data[i+1] & 0xC0) == 0x80 && (data[i+2] & 0xC0) == 0x80 && (data[i+3] & 0xC0) == 0x80) {
                    cp = ((c & 0x07) << 18) | ((data[i+1] & 0x3F) << 12) | ((data[i+2] & 0x3F) << 6) | (data[i+3] & 0x3F);
                    len = 4;
                }
            }

            if (len > 0) {
                res.code_points++;
                if (is_unicode_whitespace(cp)) in_word = false;
                else if (!in_word) { in_word = true; res.words++; }
                for(size_t j=1; j<len; ++j) res.code_units++; 
                i += len;
            } else {
                res.errors.push_back({i, data[i]});
                i++;
            }
        }
    }

    void process_utf16(const std::vector<unsigned char>& data, size_t start_offset, bool le, AnalysisResult& res) {
        bool in_word = false;
        for (size_t i = start_offset; i + 1 < data.size(); i += 2) {
            res.code_units++;
            uint16_t u1 = le ? (data[i] | (data[i+1] << 8)) : (data[i+1] | (data[i] << 8));
            uint32_t cp = u1;

            if (u1 >= 0xD800 && u1 <= 0xDBFF) {
                if (i + 3 < data.size()) {
                    uint16_t u2 = le ? (data[i+2] | (data[i+3] << 8)) : (data[i+3] | (data[i+2] << 8));
                    if (u2 >= 0xDC00 && u2 <= 0xDFFF) {
                        cp = 0x10000 + ((u1 - 0xD800) << 10) | (u2 - 0xDC00);
                        res.code_units++;
                        i += 2;
                    }
                }
            }
            res.code_points++;
            if (is_unicode_whitespace(cp)) in_word = false;
            else if (!in_word) { in_word = true; res.words++; }
        }
    }
    

};