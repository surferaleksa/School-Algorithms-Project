//
// Created by Aleksa on 12/21/2025.
//

#include "Node.h"

// Konstruktor
Node::Node(bool leaf) : keyCount(0), isLeaf(leaf) {
    for (int i = 0; i < 3; i++)
        keys[i] = nullptr;
    for (int i = 0; i < 4; i++)
        children[i] = nullptr;
}


