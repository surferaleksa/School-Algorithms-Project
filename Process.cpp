#include "Process.h"

// Inicijalizacija staticke promenljive
int Process::nextID = 0;

Process::Process(const string& name, int ttc, int mwt)
    : name(name), timeToComplete(ttc), maxWaitingTime(mwt),
      waitingTime(0), executionTime(0), processID(nextID++) {}

// Setteri
void Process::setExecutionTime(int etime) {
    executionTime = etime;
}

void Process::setWaitingTime(int wtime) {
    waitingTime = wtime;
}

// Getteri
string Process::getName() const {
    return name;
}

int Process::getTimeToComplete() const {
    return timeToComplete;
}

int Process::getMaxWaitingTime() const {
    return maxWaitingTime;
}

int Process::getWaitingTime() const {
    return waitingTime;
}

int Process::getExecutionTime() const {
    return executionTime;
}

int Process::getProcessID() const {
    return processID;
}

int Process::getRemainingTime() const {
    return timeToComplete - executionTime;
}

bool Process::isFinished() const {
    return executionTime >= timeToComplete;
}

// Pomocne metode
void Process::incrementWaitingTime(int amount) {
    waitingTime += amount;
}

void Process::incrementExecutionTime(int amount) {
    executionTime += amount;
}

void Process::resetWaitingTime() {
    waitingTime = 0;
}

// Operatori za poredjenje
// Sortiranje: prvo po waitingTime (manji first), zatim po processID (FIFO)
bool Process::operator<(const Process& other) const {
    if (waitingTime != other.waitingTime)
        return waitingTime < other.waitingTime;
    return processID < other.processID;  // FIFO za isti waitingTime
}

bool Process::operator>(const Process& other) const {
    if (waitingTime != other.waitingTime)
        return waitingTime > other.waitingTime;
    return processID > other.processID;
}

bool Process::operator==(const Process& other) const {
    // Dva procesa su ista ako imaju isti processID
    return processID == other.processID;
}

void Process::print() const {
    cout << "Process: " << name
         << " | TTC: " << timeToComplete
         << " | MWT: " << maxWaitingTime
         << " | WT: " << waitingTime
         << " | ET: " << executionTime
         << " | ID: " << processID << endl;
}

ostream& operator<<(ostream& os, const Process& p) {
    os << p.name << " (WT:" << p.waitingTime 
       << " ET:" << p.executionTime << "/" << p.timeToComplete << ")";
    return os;
}