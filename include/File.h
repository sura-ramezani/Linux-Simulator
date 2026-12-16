
#ifndef FILE_H
#define FILE_H

#include <string>
#include "Node.h"

class File : public Node {
private:
    std::string content;

public:
    File(const std::string& text = "")
        : content(text) {}

    bool is_directory() const override {
        return false;
    }

    const std::string& get_content() const {
        return content;
    }

    void set_content(const std::string& text) {
        content = text;
    }

    int get_size() const {
        return static_cast<int>(content.size());
    }
};

#endif
