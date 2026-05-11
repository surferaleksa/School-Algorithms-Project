#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include "Tree234.h"

using namespace std;

void printMenu() {
    cout << "\n=============== MENI ===============\n";
    cout << "1.  Kreiraj stablo\n";
    cout << "2.  Obrisi stablo\n";
    cout << "3.  Pretrazi proces po WT i ET\n";
    cout << "4.  Ubaci novi proces\n";
    cout << "5.  Ucitaj procese iz fajla\n";
    cout << "6.  Ispisi stablo (2-3-4 format)\n";
    cout << "7.  Ispisi stablo (RB format)\n";
    cout << "8.  Prikazi proces sa najkracim WT\n";
    cout << "9.  Ukloni proces sa najkracim WT\n";
    cout << "10. Azuriraj sva vremena cekanja\n";
    cout << "11. Simulacija - jedan korak\n";
    cout << "12. Simulacija - kompletna (sa ispisom)\n";
    cout << "0.  Izadji\n";
    cout << "====================================\n";
    cout << "Izbor: ";
}

int main() {
    Tree234* tree = nullptr;

    while (true) {
        printMenu();
        int choice;
        cin >> choice;

        switch (choice) {
            case 0:
                if (tree != nullptr) {
                    delete tree;
                    tree = nullptr;
                }
                cout << "Gotov program.\n";
                return 0;

            case 1:
                if (tree != nullptr) {
                    cout << "Stablo vec postoji!\n";
                } else {
                    tree = new Tree234();
                    cout << "Prazno 2-3-4 stablo je uspesno kreirano.\n";
                }
                break;

            case 2:
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                } else {
                    delete tree;
                    tree = nullptr;
                    cout << "Stablo je obrisano.\n";
                }
                break;

            case 3: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji! Prvo kreiraj stablo.\n";
                    break;
                }

                if (tree->isEmpty()) {
                    cout << "Stablo je prazno.\n";
                    break;
                }

                cout << "Unesite waiting time procesa: ";
                int wt;
                cin >> wt;

                cout << "Unesite execution time procesa: ";
                int et;
                cin >> et;

                Process* found = tree->search(wt, et);
                if (found != nullptr) {
                    cout << "\n=== Pronadjen proces ===\n";
                    found->print();
                } else {
                    cout << "\nProces sa WT=" << wt << " i ET=" << et << " nije pronadjen.\n";
                }
                break;
            }

            case 4: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji! Prvo kreiraj stablo.\n";
                    break;
                }

                cout << "Unesite ime procesa: ";
                string name;
                cin >> name;

                cout << "Unesite vreme zavrsavanja (TTC): ";
                int ttc;
                cin >> ttc;

                cout << "Unesite maksimalno vreme cekanja (MWT): ";
                int mwt;
                cin >> mwt;

                if (ttc <= 0 || mwt <= 0) {
                    cout << "Greska: Vremena moraju biti pozitivna!\n";
                    break;
                }

                Process* newProcess = new Process(name, ttc, mwt);
                tree->insert(newProcess);
                cout << "Proces '" << name << "' je uspesno ubacan u stablo.\n";
                break;
            }

            case 5: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji! Prvo kreiraj stablo.\n";
                    break;
                }

                cout << "Unesite ime fajla: ";
                string filename;
                cin >> filename;

                if (tree->loadFromFile(filename)) {
                    cout << "Procesi su uspesno ucitani iz fajla.\n";
                } else {
                    cout << "Greska pri ucitavanju iz fajla.\n";
                }
                break;
            }

            case 6: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                if (tree->isEmpty()) {
                    cout << "Stablo je prazno.\n";
                } else {
                    tree->print234();
                }
                break;
            }

            case 7: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                if (tree->isEmpty()) {
                    cout << "Stablo je prazno.\n";
                } else {
                    tree->printAsRBTree();
                }
                break;
            }

            case 8: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                Process* leftmost = tree->getLeftmost();
                if (leftmost != nullptr) {
                    cout << "\nProces sa najkracim vremenom cekanja:\n";
                    leftmost->print();
                } else {
                    cout << "Stablo je prazno.\n";
                }
                break;
            }

            case 9: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                Process* leftmost = tree->removeLeftmost();
                if (leftmost != nullptr) {
                    cout << "\nUklonjen proces:\n";
                    leftmost->print();
                    delete leftmost;
                } else {
                    cout << "Stablo je prazno.\n";
                }
                break;
            }

            case 10: {
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                cout << "Unesite vrednost za uvecanje WT: ";
                int amount;
                cin >> amount;

                if (amount < 0) {
                    cout << "Greska: Vrednost mora biti pozitivna!\n";
                    break;
                }

                tree->updateAllWaitingTimes(amount);
                cout << "Vremena cekanja svih procesa su uvecana za " << amount << ".\n";
                break;
            }

            case 11: {
                // Simulacija - jedan korak
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                if (tree->isEmpty()) {
                    cout << "Nema aktivnih procesa.\n";
                    break;
                }

                cout << "Unesite time slice (inkrement vremena): ";
                int timeSlice;
                cin >> timeSlice;

                if (timeSlice <= 0) {
                    cout << "Greska: Time slice mora biti pozitivan!\n";
                    break;
                }

                cout << "\n========== SIMULACIJA - JEDAN KORAK ==========\n";

                cout << "\nStanje PRE izvrsavanja:\n";
                tree->print234();

                // 1. Biranje procesa za izvrsavanje (najleviji)
                Process* current = tree->removeLeftmost();
                if (current == nullptr) {
                    cout << "Nema procesa za izvrsavanje.\n";
                    break;
                }

                cout << "\n>>> Izabran proces za izvrsavanje:\n";
                current->print();

                // 2. Odrediti vreme izvrsavanja
                int remainingTime = current->getRemainingTime();
                int executionAmount = min(timeSlice, remainingTime);

                cout << "\n>>> Izvrsavanje: " << executionAmount << " jedinica vremena\n";

                // 3. Uvecati execution time i waiting time izabranog procesa
                current->incrementExecutionTime(executionAmount);
                current->incrementWaitingTime(executionAmount);

                cout << "\n>>> Novo stanje izabranog procesa:\n";
                current->print();

                // 4. Azurirati sva vremena cekanja u stablu
                cout << "\n>>> Azuriranje vremena cekanja svih procesa u stablu...\n";
                tree->updateAllWaitingTimes(executionAmount);

                // 5. Proveriti da li je proces zavrsen
                if (current->isFinished()) {
                    cout << "\n*** PROCES " << current->getName() << " JE ZAVRSEN! ***\n";
                    delete current;
                } else {
                    cout << "\n>>> Proces se vraca u red cekanja.\n";
                    tree->insert(current);
                }

                cout << "\nStanje POSLE izvrsavanja:\n";
                tree->print234();

                cout << "\nPreostalo aktivnih procesa: " << tree->getActiveProcessCount() << "\n";
                cout << "\n=============================================\n";

                break;
            }

            case 12: {
                // Kompletna simulacija
                if (tree == nullptr) {
                    cout << "Stablo ne postoji!\n";
                    break;
                }

                if (tree->isEmpty()) {
                    cout << "Nema aktivnih procesa.\n";
                    break;
                }

                cout << "Unesite time slice (inkrement vremena): ";
                int timeSlice;
                cin >> timeSlice;

                if (timeSlice <= 0) {
                    cout << "Greska: Time slice mora biti pozitivan!\n";
                    break;
                }

                cout << "Unesite ime fajla za ispis (ili 'none' za ispis na ekran): ";
                string filename;
                cin >> filename;

                ofstream outFile;
                ostream* out = &cout;

                if (filename != "none") {
                    outFile.open(filename);
                    if (outFile.is_open()) {
                        out = &outFile;
                        cout << "Simulacija ce biti sacuvana u fajl: " << filename << "\n";
                    } else {
                        cout << "Greska pri otvaranju fajla. Ispis na ekran.\n";
                    }
                }

                *out << "========== SIMULACIJA RASPOREDIVACA PROCESA ==========\n";
                *out << "Time slice: " << timeSlice << "\n";
                *out << "Pocetan broj procesa: " << tree->getActiveProcessCount() << "\n\n";

                int step = 0;
                vector<string> completedProcesses;

                while (!tree->isEmpty()) {
                    step++;
                    *out << "\n==================== KORAK " << step << " ====================\n";

                    // Prikazi trenutno stanje stabla
                    *out << "\nTrenutno stanje reda (2-3-4 stablo):\n";
                    tree->print234(*out);

                    // Biranje procesa
                    Process* current = tree->removeLeftmost();
                    if (current == nullptr) break;

                    *out << "\n>>> Izabran proces: " << current->getName() << "\n";
                    *out << "    TTC=" << current->getTimeToComplete()
                         << " | MWT=" << current->getMaxWaitingTime()
                         << " | WT=" << current->getWaitingTime()
                         << " | ET=" << current->getExecutionTime()
                         << " | Remaining=" << current->getRemainingTime() << "\n";

                    // Izvrsavanje
                    int remainingTime = current->getRemainingTime();
                    int executionAmount = min(timeSlice, remainingTime);

                    current->incrementExecutionTime(executionAmount);
                    current->incrementWaitingTime(executionAmount);

                    *out << "\n>>> Izvrsavanje: " << executionAmount << " jedinica vremena\n";
                    *out << "    Novo ET: " << current->getExecutionTime() << "/" << current->getTimeToComplete() << "\n";
                    *out << "    Novo WT: " << current->getWaitingTime() << "\n";

                    // Azuriranje ostalih procesa
                    *out << "\n>>> Azuriranje vremena cekanja svih ostalih procesa (+%d)\n" << executionAmount;
                    tree->updateAllWaitingTimes(executionAmount);

                    // Provera da li je zavrsen
                    if (current->isFinished()) {
                        *out << "\n*** PROCES '" << current->getName() << "' JE ZAVRSEN! ***\n";
                        completedProcesses.push_back(current->getName());
                        delete current;
                    } else {
                        *out << "\n>>> Proces se vraca u red cekanja.\n";
                        tree->insert(current);
                    }

                    *out << "\n>>> Preostalo procesa: " << tree->getActiveProcessCount() << "\n";

                    // Limit za sigurnost
                    if (step > 1000) {
                        *out << "\n!!! PREKINUTO: Previse koraka (>1000) !!!\n";
                        break;
                    }
                }

                *out << "\n========== SIMULACIJA ZAVRSENA ==========\n";
                *out << "Ukupno koraka: " << step << "\n";
                *out << "Zavrseni procesi (" << completedProcesses.size() << "):\n";
                for (size_t i = 0; i < completedProcesses.size(); i++) {
                    *out << "  " << (i+1) << ". " << completedProcesses[i] << "\n";
                }
                *out << "==========================================\n";

                if (outFile.is_open()) {
                    outFile.close();
                    cout << "\nSimulacija zavrsena i sacuvana u fajl: " << filename << "\n";
                } else {
                    cout << "\nSimulacija zavrsena.\n";
                }

                break;
            }

            default:
                cout << "Nepostojeci izbor.\n";
                break;
        }
    }
}