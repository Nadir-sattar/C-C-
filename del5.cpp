#include <iostream>
#include <map>
#include <clocale>

using namespace std;

int main(){
    setlocale(LC_ALL, "sv_SE.UTF-8");

    map<int, double> konto; // NYCKEL: kontonummer, VALUE: saldo

    while (true)
    {
        cout << "\n--- BANKOMAT ---\n"
             << "1) Skapa konto\n"
             << "2) Logga in\n"
             << "0) Avsluta\n"
             << "Val: ";

        int val;
        if (!(cin >> val)) return 0;
        if (val == 0) break;

        if (val == 1)
        {
            int nr;
            cout << "Ange kontonummer: ";
            cin >> nr;

            if (konto.count(nr))
                cout << "Kontot finns redan.\n";
            else
            {
                konto[nr] = 0.0;
                cout << "Konto skapat. Saldo: 0\n";
            }
        }
        else if (val == 2)
        {
            int nr;
            cout << "Ange kontonummer: ";
            cin >> nr;

            auto it = konto.find(nr);
            if (it == konto.end())
            {
                cout << "Kontot finns inte.\n";
                continue;
            }

            while (true)
            {
                cout << "\n--- Konto " << nr << " ---\n"
                     << "1) Visa saldo\n"
                     << "2) Sätt in\n"
                     << "3) Ta ut\n"
                     << "0) Logga ut\n"
                     << "Val: ";

                int v2;
                cin >> v2;
                if (v2 == 0) break;

                if (v2 == 1)
                {
                    cout << "Saldo: " << it->second << "\n";
                }
                else if (v2 == 2)
                {
                    double belopp;
                    cout << "Belopp att sätta in: ";
                    cin >> belopp;

                    if (belopp <= 0) cout << "Ogiltigt belopp.\n";
                    else
                    {
                        it->second += belopp;
                        cout << "Nytt saldo: " << it->second << "\n";
                    }
                }
                else if (v2 == 3)
                {
                    double belopp;
                    cout << "Belopp att ta ut: ";
                    cin >> belopp;

                    if (belopp <= 0) cout << "Ogiltigt belopp.\n";
                    else if (belopp > it->second) cout << "Otillräckligt saldo.\n";
                    else
                    {
                        it->second -= belopp;
                        cout << "Nytt saldo: " << it->second << "\n";
                    }
                }
                else
                {
                    cout << "Ogiltigt val.\n";
                }
            }
        }
        else
        {
            cout << "Ogiltigt val.\n";
        }
    }
}
