#include <iostream>
#include <fstream>
#include <string>
#include <list>
#include <unordered_map>
#include <filesystem>
#include <cstdlib>
#include <ctime>

using namespace std;

struct HockeyPlayer {
    int id{};
    string namn;
    int jersey{};
    string teamName;
};

static bool ParseLine(const string& line, HockeyPlayer& p) {
    // id|namn|jersey|team
    size_t a = line.find('|'); if (a == string::npos) return false;
    size_t b = line.find('|', a + 1); if (b == string::npos) return false;
    size_t c = line.find('|', b + 1); if (c == string::npos) return false;

    p.id = stoi(line.substr(0, a));
    p.namn = line.substr(a + 1, b - a - 1);
    p.jersey = stoi(line.substr(b + 1, c - b - 1));
    p.teamName = line.substr(c + 1);
    return true;
}

static void CreateFileIfMissing(const string& path) {
    if (filesystem::exists(path)) return;

    srand((unsigned)time(nullptr));
    const char* first[] = {"Erik","Nils","Oskar","Liam","Noah","William","Elias","Hugo","Axel","Leo"};
    const char* last[]  = {"Johansson","Andersson","Karlsson","Nilsson","Eriksson","Larsson","Olsson","Persson","Svensson","Gustafsson"};
    const char* teams[] = {"Bears","Wolves","Sharks","Falcons","Tigers","Kings","Stars","Rockets","Giants","Vikings"};

    ofstream out(path);
    for (int id = 1; id <= 100000; ++id) {
        string name = string(first[rand() % 10]) + " " + last[rand() % 10];
        int jersey = (rand() % 98) + 1;
        out << id << "|" << name << "|" << jersey << "|" << teams[rand() % 10] << "\n";
    }
}

class LRUCache {
    size_t cap;
    list<HockeyPlayer> lru; // front = MRU
    unordered_map<int, list<HockeyPlayer>::iterator> where;
    string filePath;

    HockeyPlayer* Touch(list<HockeyPlayer>::iterator it) {
        lru.splice(lru.begin(), lru, it);
        return &(*lru.begin());
    }

    HockeyPlayer* InsertFront(HockeyPlayer p) {
        lru.push_front(std::move(p));
        where[lru.front().id] = lru.begin();

        if (lru.size() > cap) {
            where.erase(lru.back().id);
            lru.pop_back();
        }
        return &lru.front();
    }

    HockeyPlayer* LoadFromFile(int id) {
        ifstream in(filePath);
        string line;
        while (getline(in, line)) {
            HockeyPlayer p;
            if (ParseLine(line, p) && p.id == id)
                return InsertFront(std::move(p));
        }
        return NULL;
    }

public:
    explicit LRUCache(string filePath, size_t capacity = 10)
        : cap(capacity), filePath(std::move(filePath)) {}

    HockeyPlayer* GetPlayer(int id) {
        auto it = where.find(id);
        if (it != where.end()) return Touch(it->second);
        return LoadFromFile(id);
    }
};

int main() {
    const string file = "players.txt";
    CreateFileIfMissing(file);

    LRUCache cache(file, 10);

    while (true) {
        cout << "Ange player-id (0=exit): ";
        int id;
        if (!(cin >> id)) return 0;
        if (id == 0) break;

        HockeyPlayer* p = cache.GetPlayer(id);
        if (!p) cout << "Finns inte.\n";
        else cout << p->id << " | " << p->namn << " | #" << p->jersey << " | " << p->teamName << "\n";
    }
}
