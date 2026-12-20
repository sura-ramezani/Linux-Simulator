
#ifndef WILDCARD_H
#define WILDCARD_H

#include <string>

class Wildcard {
public:
    static bool match(const std::string& pattern,
                      const std::string& text) {
        int p = 0;
        int t = 0;
        int star = -1;
        int lastMatch = 0;

        while (t < (int)text.size()) {
            if (p < (int)pattern.size() &&
                (pattern[p] == '?' || pattern[p] == text[t])) {
                p++;
                t++;
            }
            else if (p < (int)pattern.size() &&
                     pattern[p] == '*') {
                star = p;
                lastMatch = t;
                p++;
            }
            else if (star != -1) {
                p = star + 1;
                lastMatch++;
                t = lastMatch;
            }
            else {
                return false;
            }
        }

        while (p < (int)pattern.size() && pattern[p] == '*') {
            p++;
        }

        return p == (int)pattern.size();
    }
};

#endif
