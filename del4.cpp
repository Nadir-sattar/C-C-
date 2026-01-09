#include <iostream>
#include <queue>
#include <string>
#include <ctime>
#include <limits>
#include <clocale>

using namespace std;

class Patient {
public:
    int kolappsnummer;
    string namn;
    time_t ankomstTid;

    Patient(int nr, const string& n, time_t t)
        : kolappsnummer(nr), namn(n), ankomstTid(t) {}
};

int main() {
    setlocale(LC_ALL, "sv_SE.UTF-8");
    queue<Patient> q;
    int nextNr = 1;

    while (true) {
        cout << "\nAntal i kö: " << q.size() << "\n";
        cout << "1) Ny patient  2) Ropa in nästa patient 0) Avsluta\nVal: ";

        int choice;
        if (!(cin >> choice)) return 0;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 0) break;

        if (choice == 1) {
            string namn;
            cout << "Namn: ";
            getline(cin, namn);

            q.emplace(nextNr, namn, time(nullptr));
            cout << "patient inlagd. Kölappsnummer: " << nextNr << "\n";
            nextNr++;
        }
        else if (choice == 2) {
            if (q.empty()) {
                cout << "Kön är tom.\n";
            } else {
                Patient c = q.front();
                q.pop();
                long long waited = (long long)difftime(time(nullptr), c.ankomstTid);

                long long minutes = waited / 60;
                long long seconds = waited % 60;

                cout << "Ropar in patient " << c.kolappsnummer
                << " (" << c.namn << ") har väntat i "
                << minutes << " min " << seconds << " sekunder.\n";

            }
        }
        else {
            cout << "Ogiltigt val.\n";
        }
    }
}
