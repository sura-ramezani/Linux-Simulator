#ifndef CONTEXT_H
#define CONTEXT_H

#include <string>

class Context {
private:
    std::string username;
    std::string hostname;

public:
    Context()
        : username("kimia"), hostname("linux-sim") {
    }

    std::string get_username() const {
        return username;
    }

    std::string get_hostname() const {
        return hostname;
    }
};

#endif