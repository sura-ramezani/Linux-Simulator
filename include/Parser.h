
#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <cctype>

class Parser {
public:
    static bool parse(const std::string& input,
                      std::vector<std::string>& parts) {
        parts.clear();

        std::string word;
        bool insideQuotes = false;

        for (std::size_t i = 0; i < input.size(); i++) {
            char ch = input[i];

            if (ch == '"') {
                insideQuotes = !insideQuotes;
            }
            else if (std::isspace(static_cast<unsigned char>(ch))
                     && !insideQuotes) {
                if (!word.empty()) {
                    parts.push_back(word);
                    word.clear();
                }
            }
            else {
                word += ch;
            }
        }

        if (insideQuotes) {
            parts.clear();
            return false;
        }

        if (!word.empty()) {
            parts.push_back(word);
        }

        return true;
    }
};

#endif
