#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <sstream>

class Parser {
public:
    static bool parse(const std::string& input,
                      std::vector<std::string>& parts) {
        parts.clear();

        std::istringstream stream(input);
        std::string word;

        while (stream >> word) {
            parts.push_back(word);
        }

        return true;
    }
};

#endif
