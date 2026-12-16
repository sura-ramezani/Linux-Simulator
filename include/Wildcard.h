#ifndef WILDCARD_H
#define WILDCARD_H

#include <string>

using namespace std;

class Wildcard {
public:
    static bool match(string pattern, string text) {
        int p = 0;
        int t = 0;
        int star = -1;
        int lastMatch = 0;

        while (t < text.length()) {
            if (p < pattern.length() &&
                (pattern[p] == '?' || pattern[p] == text[t])) {
                p++;
                t++;
            }
            else if (p < pattern.length() && pattern[p] == '*') {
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

        while (p < pattern.length() && pattern[p] == '*') {
            p++;
        }

        return p == pattern.length();
    }
};

#endif