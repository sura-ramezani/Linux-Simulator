#ifndef NODE_H
#define NODE_H

#include <string>
using namespace std;

class Node {
public:
    virtual ~Node() {}

    virtual string get_name() const = 0;
    virtual bool is_directory() const = 0;
};

#endif