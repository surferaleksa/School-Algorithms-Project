#ifndef TREE234_H
#define TREE234_H
#include <vector>
#include <fstream>
#include "Node.h"

class Tree234 {
private:
    Node* root;

    // Pomocne privatne metode
    void split(Node* parent, int childIndex);
    void insertNonFull(Node* node, Process* process);
    Node* searchNode(Node* node, int waitingTime, int executionTime);
    void destroyTreeIterative();
    void removeLeftmostHelper();

public:
    Tree234();
    ~Tree234();

    bool isEmpty() const;

    // Osnovne operacije
    void insert(Process* process);
    Process* search(int waitingTime, int executionTime);
    Process* searchByName(const string& name);

    // Specijalne operacije za scheduler
    Process* getLeftmost();
    Process* removeLeftmost();
    void updateAllWaitingTimes(int amount);
    int getActiveProcessCount() const;
    vector<Process*> getAllProcesses();
    void clear();

    // Ucitavanje iz fajla
    bool loadFromFile(const string& filename);

    // Ispis
    void print234(std::ostream& os = std::cout) const;
    void printAsRBTree(std::ostream& os = std::cout) const;

    friend std::ostream& operator<<(std::ostream& os, const Tree234& tree);
};

#endif