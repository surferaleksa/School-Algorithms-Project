#ifndef ASP2DOMACI2_NODE_H
#define ASP2DOMACI2_NODE_H

#include "Process.h"

class Node {
public:
    int keyCount;              // 1, 2 ili 3
    Process* keys[3];          // uvek 3 mesta
    Node* children[4];         // uvek 4 pokazivača
    bool isLeaf;

    // deklaracije
    Node(bool leaf = true);
};

#endif //ASP2DOMACI2_NODE_H
