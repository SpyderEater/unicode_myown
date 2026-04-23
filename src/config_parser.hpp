#include <vector>
#include <string>
#include <map>
#include <fstream>


class Config {
public:
    std::map<std::string, std::string> settings;
    std::vector<std::string> extensions;

    bool load(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            std::size_t sep = line.find('=');
            if (sep == std::string::npos) continue;

            std::string key = line.substr(0, sep);
            std::string value = line.substr(sep + 1);

            auto clean = [](std::string& s) {
                s.erase(0, s.find_first_not_of(" \t\""));
                s.erase(s.find_last_not_of(" \t\"\r\n") + 1);
            };
            clean(key); clean(value);

            if (key == "indexing_extensions") {
                extensions.push_back(value);
            } else {
                settings[key] = value;
            }
        }
        return true;
    }
};