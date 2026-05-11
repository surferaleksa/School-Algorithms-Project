#include "Tree234.h"
#include <stack>
#include <queue>
#include <iostream>
#include <iomanip>
#include <functional>
#include <vector>
using namespace std;

// ========== KONSTRUKTOR I DESTRUKTOR ==========

Tree234::Tree234() : root(nullptr) {}

Tree234::~Tree234() {
    destroyTreeIterative();
}

void Tree234::destroyTreeIterative() {
    if (root == nullptr) return;

    stack<Node*> nodeStack;
    nodeStack.push(root);

    while (!nodeStack.empty()) {
        Node* current = nodeStack.top();
        nodeStack.pop();

        // Dodaj decu na stek
        if (!current->isLeaf) {
            for (int i = 0; i <= current->keyCount; i++) {
                if (current->children[i] != nullptr)
                    nodeStack.push(current->children[i]);
            }
        }

        // Obrisi kljuceve (Process*)
        for (int i = 0; i < current->keyCount; i++) {
            delete current->keys[i];
        }

        // Obrisi cvor
        delete current;
    }

    root = nullptr;
}

bool Tree234::isEmpty() const {
    return root == nullptr;
}

// ========== SPLIT OPERACIJA ==========

void Tree234::split(Node* parent, int childIndex) {
    Node* fullChild = parent->children[childIndex];
    Node* newNode = new Node(fullChild->isLeaf);

    // Prebaci srednji kljuc u roditelja
    Process* middleKey = fullChild->keys[1];

    // Novi cvor dobija desni kljuc
    newNode->keys[0] = fullChild->keys[2];
    newNode->keyCount = 1;

    // Pun cvor zadrzava levi kljuc
    fullChild->keys[2] = nullptr;
    fullChild->keyCount = 1;

    // Ako nije list, prebaci decu
    if (!fullChild->isLeaf) {
        newNode->children[0] = fullChild->children[2];
        newNode->children[1] = fullChild->children[3];
        fullChild->children[2] = nullptr;
        fullChild->children[3] = nullptr;
    }

    // Ubaci srednji kljuc u roditelja
    for (int i = parent->keyCount; i > childIndex; i--) {
        parent->keys[i] = parent->keys[i-1];
        parent->children[i+1] = parent->children[i];
    }

    parent->keys[childIndex] = middleKey;
    parent->children[childIndex+1] = newNode;
    parent->keyCount++;
}

// ========== INSERT ==========

void Tree234::insert(Process* process) {
    if (root == nullptr) {
        root = new Node(true);
        root->keys[0] = process;
        root->keyCount = 1;
        return;
    }

    // Ako je koren pun, split
    if (root->keyCount == 3) {
        Node* newRoot = new Node(false);
        newRoot->children[0] = root;
        split(newRoot, 0);
        root = newRoot;
    }

    insertNonFull(root, process);
}

void Tree234::insertNonFull(Node* node, Process* process) {
    int i = node->keyCount - 1;

    if (node->isLeaf) {
        // Ubaci u list
        while (i >= 0 && *process < *(node->keys[i])) {
            node->keys[i+1] = node->keys[i];
            i--;
        }
        node->keys[i+1] = process;
        node->keyCount++;
    } else {
        // Pronadji dete
        while (i >= 0 && *process < *(node->keys[i])) {
            i--;
        }
        i++;

        // Ako je dete puno, split
        if (node->children[i]->keyCount == 3) {
            split(node, i);
            if (*process > *(node->keys[i])) {
                i++;
            }
        }

        insertNonFull(node->children[i], process);
    }
}

// ========== SEARCH PO WAITING TIME I EXECUTION TIME ==========

Process* Tree234::search(int waitingTime, int executionTime) {
    Node* foundNode = searchNode(root, waitingTime, executionTime);
    if (foundNode == nullptr) return nullptr;

    // Pronadji kljuc u cvoru
    for (int i = 0; i < foundNode->keyCount; i++) {
        if (foundNode->keys[i]->getWaitingTime() == waitingTime &&
            foundNode->keys[i]->getExecutionTime() == executionTime) {
            return foundNode->keys[i];
        }
    }

    return nullptr;
}

Node* Tree234::searchNode(Node* node, int waitingTime, int executionTime) {
    if (node == nullptr) return nullptr;

    // Pretrazi kljuceve u cvoru
    for (int i = 0; i < node->keyCount; i++) {
        if (node->keys[i]->getWaitingTime() == waitingTime &&
            node->keys[i]->getExecutionTime() == executionTime) {
            return node;
        }
    }

    // Pretrazi decu
    if (!node->isLeaf) {
        for (int i = 0; i <= node->keyCount; i++) {
            Node* result = searchNode(node->children[i], waitingTime, executionTime);
            if (result != nullptr) return result;
        }
    }

    return nullptr;
}

// ========== SEARCH PO IMENU (POMOCNA) ==========

Process* Tree234::searchByName(const string& name) {
    if (root == nullptr) return nullptr;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        // Pretrazi kljuceve
        for (int i = 0; i < current->keyCount; i++) {
            if (current->keys[i]->getName() == name) {
                return current->keys[i];
            }
        }

        // Dodaj decu
        if (!current->isLeaf) {
            for (int i = 0; i <= current->keyCount; i++) {
                if (current->children[i] != nullptr)
                    q.push(current->children[i]);
            }
        }
    }

    return nullptr;
}

// ========== LEFTMOST ==========

Process* Tree234::getLeftmost() {
    if (root == nullptr) return nullptr;

    Node* current = root;
    while (!current->isLeaf) {
        current = current->children[0];
    }

    return current->keys[0];
}

Process* Tree234::removeLeftmost() {
    if (root == nullptr) return nullptr;

    Process* leftmost = getLeftmost();
    if (leftmost == nullptr) return nullptr;

    // Kreiraj kopiju procesa pre brisanja
    Process* result = new Process(leftmost->getName(),
                                   leftmost->getTimeToComplete(),
                                   leftmost->getMaxWaitingTime());
    result->setWaitingTime(leftmost->getWaitingTime());
    result->setExecutionTime(leftmost->getExecutionTime());

    // Obrisi originalni proces iz stabla
    removeLeftmostHelper();

    return result;
}

void Tree234::removeLeftmostHelper() {
    if (root == nullptr) return;

    // Pronadji putanju do najlevijeg lista
    stack<Node*> path;
    stack<int> childIndices;

    Node* current = root;
    path.push(current);

    while (!current->isLeaf) {
        childIndices.push(0); // uvek idemo nalevo
        current = current->children[0];
        path.push(current);
    }

    // Current je sada najleviji list
    // Obrisi Process objekat
    delete current->keys[0];

    // Pomeri kljuceve ulevo
    for (int i = 0; i < current->keyCount - 1; i++) {
        current->keys[i] = current->keys[i + 1];
    }
    current->keys[current->keyCount - 1] = nullptr;
    current->keyCount--;

    // Ako list nije prazan, gotovo
    if (current->keyCount > 0) {
        return;
    }

    // List je prazan, mora se fixovati stablo
    path.pop(); // ukloni prazan list

    // Ako je to bio jedini cvor
    if (path.empty()) {
        delete current;
        root = nullptr;
        return;
    }

    // Fiksiranje stabla odozdo nagore
    while (!path.empty()) {
        Node* parent = path.top();
        path.pop();

        int childIdx = childIndices.empty() ? 0 : childIndices.top();
        if (!childIndices.empty()) childIndices.pop();

        // Ako je dete prazno, pokusaj borrowing ili merging
        if (parent->children[childIdx] != nullptr && parent->children[childIdx]->keyCount == 0) {
            Node* emptyChild = parent->children[childIdx];

            // Pokusaj borrow sa desnog brata
            if (childIdx < parent->keyCount && parent->children[childIdx + 1] != nullptr
                && parent->children[childIdx + 1]->keyCount > 1) {

                Node* rightSibling = parent->children[childIdx + 1];

                // Pomeri kljuc iz roditelja u prazno dete
                emptyChild->keys[0] = parent->keys[childIdx];
                emptyChild->keyCount = 1;

                // Pomeri prvi kljuc desnog brata u roditelja
                parent->keys[childIdx] = rightSibling->keys[0];

                // Pomeri kljuceve u desnom bratu
                for (int i = 0; i < rightSibling->keyCount - 1; i++) {
                    rightSibling->keys[i] = rightSibling->keys[i + 1];
                }
                rightSibling->keys[rightSibling->keyCount - 1] = nullptr;

                // Prebaci dete ako postoji
                if (!rightSibling->isLeaf) {
                    emptyChild->children[1] = rightSibling->children[0];
                    for (int i = 0; i <= rightSibling->keyCount - 1; i++) {
                        rightSibling->children[i] = rightSibling->children[i + 1];
                    }
                    rightSibling->children[rightSibling->keyCount] = nullptr;
                }

                rightSibling->keyCount--;
                return;
            }

            // Pokusaj borrow sa levog brata
            if (childIdx > 0 && parent->children[childIdx - 1] != nullptr
                && parent->children[childIdx - 1]->keyCount > 1) {

                Node* leftSibling = parent->children[childIdx - 1];

                // Pomeri kljuc iz roditelja u prazno dete
                emptyChild->keys[0] = parent->keys[childIdx - 1];
                emptyChild->keyCount = 1;

                // Pomeri poslednji kljuc levog brata u roditelja
                parent->keys[childIdx - 1] = leftSibling->keys[leftSibling->keyCount - 1];
                leftSibling->keys[leftSibling->keyCount - 1] = nullptr;

                // Prebaci dete ako postoji
                if (!leftSibling->isLeaf) {
                    emptyChild->children[0] = leftSibling->children[leftSibling->keyCount];
                    leftSibling->children[leftSibling->keyCount] = nullptr;
                }

                leftSibling->keyCount--;
                return;
            }

            // Merge sa bratom
            if (childIdx < parent->keyCount && parent->children[childIdx + 1] != nullptr) {
                // Merge sa desnim bratom
                Node* rightSibling = parent->children[childIdx + 1];

                // Dodaj kljuc iz roditelja u desnog brata
                for (int i = rightSibling->keyCount; i > 0; i--) {
                    rightSibling->keys[i] = rightSibling->keys[i - 1];
                }
                rightSibling->keys[0] = parent->keys[childIdx];
                rightSibling->keyCount++;

                // Prebaci decu ako postoje
                if (!rightSibling->isLeaf && !emptyChild->isLeaf) {
                    for (int i = rightSibling->keyCount; i > 0; i--) {
                        rightSibling->children[i] = rightSibling->children[i - 1];
                    }
                    rightSibling->children[0] = emptyChild->children[0];
                }

                // Obrisi prazno dete
                delete emptyChild;

                // Ukloni kljuc i dete iz roditelja
                for (int i = childIdx; i < parent->keyCount - 1; i++) {
                    parent->keys[i] = parent->keys[i + 1];
                }
                parent->keys[parent->keyCount - 1] = nullptr;

                for (int i = childIdx; i < parent->keyCount; i++) {
                    parent->children[i] = parent->children[i + 1];
                }
                parent->children[parent->keyCount] = nullptr;

                parent->keyCount--;

                // Ako je roditelj prazan i to je koren
                if (parent->keyCount == 0 && parent == root) {
                    root = rightSibling;
                    delete parent;
                    return;
                }

                // Ako roditelj nije prazan, gotovo
                if (parent->keyCount > 0) {
                    return;
                }

                // Nastavi sa fiksiranjem navise
                current = parent;
                continue;

            } else if (childIdx > 0 && parent->children[childIdx - 1] != nullptr) {
                // Merge sa levim bratom
                Node* leftSibling = parent->children[childIdx - 1];

                // Dodaj kljuc iz roditelja u levog brata
                leftSibling->keys[leftSibling->keyCount] = parent->keys[childIdx - 1];
                leftSibling->keyCount++;

                // Prebaci decu ako postoje
                if (!leftSibling->isLeaf && !emptyChild->isLeaf) {
                    leftSibling->children[leftSibling->keyCount] = emptyChild->children[0];
                }

                // Obrisi prazno dete
                delete emptyChild;

                // Ukloni kljuc i dete iz roditelja
                for (int i = childIdx - 1; i < parent->keyCount - 1; i++) {
                    parent->keys[i] = parent->keys[i + 1];
                }
                parent->keys[parent->keyCount - 1] = nullptr;

                for (int i = childIdx; i < parent->keyCount; i++) {
                    parent->children[i] = parent->children[i + 1];
                }
                parent->children[parent->keyCount] = nullptr;

                parent->keyCount--;

                // Ako je roditelj prazan i to je koren
                if (parent->keyCount == 0 && parent == root) {
                    root = leftSibling;
                    delete parent;
                    return;
                }

                // Ako roditelj nije prazan, gotovo
                if (parent->keyCount > 0) {
                    return;
                }

                // Nastavi sa fiksiranjem navise
                current = parent;
                continue;
            }
        }

        break;
    }
}

// ========== UPDATE WAITING TIMES ==========

void Tree234::updateAllWaitingTimes(int amount) {
    if (root == nullptr) return;

    // Izvuci sve procese iz stabla
    vector<Process*> allProcesses = getAllProcesses();

    // Ocisti stablo ali ne brisi procese
    clear();

    // Azuriraj svaki proces i proveri MWT
    for (Process* p : allProcesses) {
        p->incrementWaitingTime(amount);

        // Ako je dostigao ili prestigao MWT, resetuj WT
        while (p->getWaitingTime() >= p->getMaxWaitingTime()) {
            p->setWaitingTime(p->getWaitingTime() - p->getMaxWaitingTime());
        }

        // Reinsertuj proces
        insert(p);
    }
}

vector<Process*> Tree234::getAllProcesses() {
    vector<Process*> processes;
    if (root == nullptr) return processes;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        for (int i = 0; i < current->keyCount; i++) {
            processes.push_back(current->keys[i]);
        }

        if (!current->isLeaf) {
            for (int i = 0; i <= current->keyCount; i++) {
                if (current->children[i] != nullptr)
                    q.push(current->children[i]);
            }
        }
    }

    return processes;
}

void Tree234::clear() {
    if (root == nullptr) return;

    stack<Node*> nodeStack;
    nodeStack.push(root);

    while (!nodeStack.empty()) {
        Node* current = nodeStack.top();
        nodeStack.pop();

        // Dodaj decu na stek
        if (!current->isLeaf) {
            for (int i = 0; i <= current->keyCount; i++) {
                if (current->children[i] != nullptr)
                    nodeStack.push(current->children[i]);
            }
        }

        // NE brisi Process objekte, samo postavi na nullptr
        for (int i = 0; i < current->keyCount; i++) {
            current->keys[i] = nullptr;
        }

        // Obrisi cvor
        delete current;
    }

    root = nullptr;
}

// ========== REMOVE PO WAITING TIME I EXECUTION TIME ==========
// Napomena: Opcija 9 (removeLeftmost) koristi svoju implementaciju
// Ova funkcija nije implementirana jer nije potrebna za scheduler

// ========== LOAD FROM FILE ==========

bool Tree234::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Greska pri otvaranju fajla: " << filename << endl;
        return false;
    }

    string name;
    int ttc, mwt;
    int count = 0;

    while (file >> name >> ttc >> mwt) {
        Process* p = new Process(name, ttc, mwt);
        insert(p);
        count++;
    }

    file.close();
    cout << "Ucitano " << count << " procesa iz fajla." << endl;
    return true;
}

// ========== PRINT 2-3-4 STABLO ==========

void Tree234::print234(ostream& os) const {
    if (root == nullptr) {
        os << "Prazno stablo." << endl;
        return;
    }

    os << "\n========== 2-3-4 STABLO (Level Order) ==========\n\n";

    queue<pair<Node*, string>> q; // pair = (node, position_label)
    q.push({root, "ROOT"});
    int level = 0;

    while (!q.empty()) {
        int levelSize = q.size();
        os << "LEVEL " << level << ":\n";
        os << string(60, '-') << "\n";

        for (int i = 0; i < levelSize; i++) {
            auto [current, label] = q.front();
            q.pop();

            // Ispis labele pozicije
            os << "[" << label << "] ";

            // Ispis svih kljuceva u cvoru
            os << "Node(";
            for (int j = 0; j < current->keyCount; j++) {
                if (j > 0) os << " | ";
                os << current->keys[j]->getName()
                   << ":WT=" << current->keys[j]->getWaitingTime();
            }
            os << ")";

            // Dodaj decu u red sa oznakama
            if (!current->isLeaf) {
                os << " => Children: ";
                for (int j = 0; j <= current->keyCount; j++) {
                    if (current->children[j] != nullptr) {
                        string childLabel = label + ".C" + to_string(j);
                        q.push({current->children[j], childLabel});
                        os << "C" << j;
                        if (j < current->keyCount) os << ", ";
                    }
                }
            } else {
                os << " (LEAF)";
            }

            os << "\n";
        }
        os << "\n";
        level++;
    }

    os << "================================================\n";
    os << "Legenda: C0=najlevije dete, C1=srednje dete, itd.\n";
    os << "================================================\n";
}

// ========== PRINT AS RB TREE ==========

void Tree234::printAsRBTree(ostream& os) const {
    if (root == nullptr) {
        os << "Prazno stablo." << endl;
        return;
    }

    os << "\n========== CRVENO-CRNO STABLO (Level Order) ==========\n";
    os << "Legenda: [C]=CRNO, [R]=CRVENO, L=Left child, R=Right child\n\n";

    // Struktura za RB cvor sa informacijom o poziciji
    struct RBNode {
        Process* key;
        bool isRed;
        string position; // "ROOT", "L", "R", "LL", "LR", itd.
        vector<RBNode*> children; // [0]=right, [1]=left (za standardno binarno stablo)
        RBNode(Process* k, bool red, string pos) : key(k), isRed(red), position(pos) {}
    };

    // Pretvaramo 2-3-4 u RB strukturu
    function<RBNode*(Node*, string)> convertToRB = [&](Node* node, string position) -> RBNode* {
        if (node == nullptr) return nullptr;

        RBNode* rbRoot = nullptr;

        if (node->keyCount == 1) {
            // 2-node -> 1 crni cvor
            rbRoot = new RBNode(node->keys[0], false, position);
            if (!node->isLeaf) {
                rbRoot->children.push_back(convertToRB(node->children[1], position + ".R")); // desno
                rbRoot->children.push_back(convertToRB(node->children[0], position + ".L")); // levo
            }

        } else if (node->keyCount == 2) {
            // 3-node -> crni roditelj (keys[1]) + crveno levo dete (keys[0])
            rbRoot = new RBNode(node->keys[1], false, position);
            RBNode* redLeft = new RBNode(node->keys[0], true, position + ".L");

            if (!node->isLeaf) {
                rbRoot->children.push_back(convertToRB(node->children[2], position + ".R")); // desno od crnog
                rbRoot->children.push_back(redLeft); // crveno levo dete

                redLeft->children.push_back(convertToRB(node->children[1], position + ".L.R")); // desno od crvenog
                redLeft->children.push_back(convertToRB(node->children[0], position + ".L.L")); // levo od crvenog
            } else {
                rbRoot->children.push_back(nullptr);
                rbRoot->children.push_back(redLeft);
            }

        } else if (node->keyCount == 3) {
            // 4-node -> crni roditelj (keys[1]) + crveno desno (keys[2]) + crveno levo (keys[0])
            rbRoot = new RBNode(node->keys[1], false, position);
            RBNode* redRight = new RBNode(node->keys[2], true, position + ".R");
            RBNode* redLeft = new RBNode(node->keys[0], true, position + ".L");

            if (!node->isLeaf) {
                rbRoot->children.push_back(redRight);
                rbRoot->children.push_back(redLeft);

                redRight->children.push_back(convertToRB(node->children[3], position + ".R.R"));
                redRight->children.push_back(convertToRB(node->children[2], position + ".R.L"));

                redLeft->children.push_back(convertToRB(node->children[1], position + ".L.R"));
                redLeft->children.push_back(convertToRB(node->children[0], position + ".L.L"));
            } else {
                rbRoot->children.push_back(redRight);
                rbRoot->children.push_back(redLeft);
            }
        }

        return rbRoot;
    };

    RBNode* rbRoot = convertToRB(root, "ROOT");

    // Level-order ispis RB stabla sa pozicijama
    queue<RBNode*> q;
    q.push(rbRoot);
    int level = 0;

    while (!q.empty()) {
        int levelSize = q.size();
        os << "LEVEL " << level << ":\n";
        os << string(60, '-') << "\n";

        for (int i = 0; i < levelSize; i++) {
            RBNode* current = q.front();
            q.pop();

            if (current == nullptr) continue;

            string color = current->isRed ? "[R]" : "[C]";

            // Ispis pozicije
            os << "[" << current->position << "] ";

            // Ispis cvora
            os << color << " " << current->key->getName()
               << "(WT:" << current->key->getWaitingTime() << ")";

            // Informacija o deci
            if (!current->children.empty()) {
                bool hasRight = current->children[0] != nullptr;
                bool hasLeft = current->children[1] != nullptr;

                if (hasRight || hasLeft) {
                    os << " => ";
                    if (hasLeft) os << "L:Yes";
                    if (hasLeft && hasRight) os << ", ";
                    if (hasRight) os << "R:Yes";
                }
            }

            os << "\n";

            // Dodaj decu
            for (auto child : current->children) {
                q.push(child);
            }
        }
        os << "\n";
        level++;
    }

    // Oslobodi memoriju RB stabla
    function<void(RBNode*)> cleanup = [&](RBNode* node) {
        if (node == nullptr) return;
        for (auto child : node->children) cleanup(child);
        delete node;
    };
    cleanup(rbRoot);

    os << "======================================================\n";
    os << "Legenda: ROOT.L = levo od korena, ROOT.R = desno od korena\n";
    os << "         ROOT.L.L = levo-levo, ROOT.L.R = levo-desno\n";
    os << "======================================================\n";
}

// ========== SCHEDULER HELPER FUNCTIONS ==========

int Tree234::getActiveProcessCount() const {
    if (root == nullptr) return 0;

    int count = 0;
    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        count += current->keyCount;

        if (!current->isLeaf) {
            for (int i = 0; i <= current->keyCount; i++) {
                if (current->children[i] != nullptr)
                    q.push(current->children[i]);
            }
        }
    }

    return count;
}

// ========== OPERATOR << ==========

ostream& operator<<(ostream& os, const Tree234& tree) {
    tree.print234(os);
    return os;
}