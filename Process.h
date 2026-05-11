#ifndef ASP2DOMACI2_PROCESS_H
#define ASP2DOMACI2_PROCESS_H
#include <string>
#include <iostream>
using namespace std;

class Process {
private:
    string name;
    int timeToComplete;
    int maxWaitingTime;
    int waitingTime;
    int executionTime;
    static int nextID;  // staticka promenljiva za dodelu ID-a
    int processID;      // jedinstveni ID za FIFO sortiranje

public:
    Process(const string& name, int ttc, int mwt);

    void setWaitingTime(int wtime);
    void setExecutionTime(int etime);

    string getName() const;
    int getTimeToComplete() const;
    int getMaxWaitingTime() const;
    int getWaitingTime() const;
    int getExecutionTime() const;
    int getRemainingTime() const;
    bool isFinished() const;
    int getProcessID() const;

    void incrementWaitingTime(int amount);
    void incrementExecutionTime(int amount);
    void resetWaitingTime();

    // Operatori za poredjenje:
    // Prvo po waitingTime (manji je bolji - dolazi pre)
    // Ako je waitingTime isti, onda po processID (manji ID = ranije ubacen = FIFO)
    bool operator<(const Process& other) const;
    bool operator>(const Process& other) const;
    bool operator==(const Process& other) const;

    void print() const;
    friend ostream& operator<<(ostream& os, const Process& p);
};

#endif //ASP2DOMACI2_PROCESS_H