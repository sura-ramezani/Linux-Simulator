
#ifndef WILDCARD_H
#define WILDCARD_H

#include <string>
#include <vector>

class Wildcard {
private:
    static bool match_class(
        const std::string& pattern,
        std::size_t& p,
        char ch
    ) {
        std::size_t end = pattern.find(']', p + 1);

        if (end == std::string::npos) {
            return ch == '[';
        }

        std::size_t i = p + 1;
        bool negate = false;

        if (i < end && pattern[i] == '!') {
            negate = true;
            i++;
        }

        bool found = false;

        while (i < end) {
            if (i + 2 < end && pattern[i + 1] == '-') {
                if (ch >= pattern[i] && ch <= pattern[i + 2]) {
                    found = true;
                }
                i += 3;
            }
            else {
                if (ch == pattern[i]) {
                    found = true;
                }
                i++;
            }
        }

        p = end + 1;

        return negate ? !found : found;
    }

    static bool match_part(
        const std::string& pattern,
        const std::string& text,
        std::size_t p,
        std::size_t t,
        std::vector<std::vector<int> >& memo
    ) {
        if (memo[p][t] != -1) {
            return memo[p][t] == 1;
        }

        bool result = false;

        if (p == pattern.size()) {
            result = (t == text.size());
        }
        else if (pattern[p] == '*') {
            result = match_part(pattern, text, p + 1, t, memo);

            if (!result && t < text.size()) {
                result = match_part(
                    pattern, text, p, t + 1, memo
                );
            }
        }
        else if (t < text.size()) {
            if (pattern[p] == '?') {
                result = match_part(
                    pattern, text, p + 1, t + 1, memo
                );
            }
            else if (pattern[p] == '[') {
                std::size_t next = p;

                if (match_class(pattern, next, text[t])) {
                    result = match_part(
                        pattern, text, next, t + 1, memo
                    );
                }
                else if (next == p) {
                    result = false;
                }
            }
            else if (pattern[p] == text[t]) {
                result = match_part(
                    pattern, text, p + 1, t + 1, memo
                );
            }
        }

        memo[p][t] = result ? 1 : 0;
        return result;
    }

public:
    static bool match(
        const std::string& pattern,
        const std::string& text
    ) {
        std::vector<std::vector<int> > memo(
            pattern.size() + 1,
            std::vector<int>(text.size() + 1, -1)
        );

        return match_part(pattern, text, 0, 0, memo);
    }
};

#endif

