
#ifndef NODE_H
#define NODE_H

class Node {
public:
    virtual ~Node() {}

    virtual bool is_directory() const = 0;
};

#endif
