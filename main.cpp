#include <iostream>
#include <fstream>
#include <string>
#include "json.hpp"

using Json = nlohmann::json;


Json loadFile(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    Json j;
    in >> j;
    return j;
}


void compareJson(const Json& first, const Json& second, const std::string& prefix = "") {
    for (auto it = first.begin(); it != first.end(); ++it) {
        std::string key = prefix.empty() ? it.key() : prefix + "." + it.key();

        if (second.contains(it.key())) {
            if (it.value().is_structured()) {
                compareJson(it.value(), second.at(it.key()), key);
            } else if (it.value() != second.at(it.key())) {
                std::cout << "Value mismatch at [" << key << "]: "
                          << it.value() << " vs " << second.at(it.key()) << "\n";
            }
        } else {
            std::cout << "Key missing in second: [" << key << "]\n";
        }
    }

    for (auto it = second.begin(); it != second.end(); ++it) {
        std::string key = prefix.empty() ? it.key() : prefix + "." + it.key();
        if (!first.contains(it.key())) {
            std::cout << "Key missing in first: [" << key << "]\n";
        }
    }
}

int main() {
    try {
        Json j1 = loadFile("sample.json");
        Json j2 = loadFile("sample2.json");

        std::cout << "Comparing JSON files...\n\n";
        compareJson(j1, j2);

        std::cout << "\nDone.\n";
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
    }

    return 0;
}
