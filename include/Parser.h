#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>

using namespace std;

class Parser {
public:
    static bool parse(string input, vector<string>& parts) {
        parts.clear();

        string word;
        bool insideQuotes = false;

        for (int i = 0; i < input.length(); i++) {
            char ch = input[i];

            if (ch == '"') {
                insideQuotes = !insideQuotes;
            }
            else if (ch == ' ' && !insideQuotes) {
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
            return false;
        }

        if (!word.empty()) {
            parts.push_back(word);
        }

        return true;
    }
};

#endif