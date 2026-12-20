#include <iostream>
#include <string>
#include <chrono>

using namespace std;
using namespace std::chrono;

struct SongNode {
    int songID;
    string songName;
    string artist;
    int duration;
    SongNode* next;

    SongNode(int id, const string& name, const string& art, int dur)
        : songID(id), songName(name), artist(art), duration(dur), next(nullptr) {}
};

class Playlist {
private:
    SongNode* head;
    SongNode* tail;
    SongNode* current;  // növbəti çalınacaq mahnı (nullptr -> əvvəldən)
    int count;

public:
    Playlist() : head(nullptr), tail(nullptr), current(nullptr), count(0) {}

    Playlist(const Playlist&) = delete;
    Playlist& operator=(const Playlist&) = delete;

    ~Playlist() {
        while (head != nullptr) {
            SongNode* t = head;
            head = head->next;
            delete t;
        }
    }

    SongNode* searchSong(int id) const {
        for (SongNode* t = head; t != nullptr; t = t->next)
            if (t->songID == id) return t;
        return nullptr;
    }

    bool addSong(int id, const string& name, const string& artist, int duration) {
        if (searchSong(id) != nullptr) return false;  // ID təkrarlana bilməz
        SongNode* n = new SongNode(id, name, artist, duration);
        if (head == nullptr) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
        return true;
    }

    bool deleteSong(int id) {
        SongNode* prev = nullptr;
        SongNode* cur = head;
        while (cur != nullptr && cur->songID != id) {
            prev = cur;
            cur = cur->next;
        }
        if (cur == nullptr) return false;

        if (prev != nullptr) prev->next = cur->next;
        else head = cur->next;
        if (cur == tail) tail = prev;
        if (cur == current) current = cur->next;

        delete cur;
        count--;
        return true;
    }

    void displayPlaylist() const {
        cout << "--- Playlist ---\n";
        if (head == nullptr) { cout << "(empty)\n"; return; }
        for (SongNode* t = head; t != nullptr; t = t->next)
            cout << "ID: " << t->songID << " | " << t->songName << " - "
                 << t->artist << " | " << t->duration << "s\n";
    }

    int countSongs() const { return count; }

    bool playNextSong() {
        if (head == nullptr) return false;
        if (current == nullptr) current = head;
        cout << "Now playing: " << current->songName << " - " << current->artist << "\n";
        current = current->next;
        return true;
    }
};

// ---------- Benchmark ----------
static double elapsedMs(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

void benchmark() {
    int sizes[] = {100, 1000, 10000};
    volatile int sink = 0;
    cout << "\nN | Insert (ms) | Search (ms) | Delete (ms)\n";
    for (int N : sizes) {
        Playlist p;
        auto t0 = steady_clock::now();
        for (int i = 1; i <= N; i++) p.addSong(i, "Song", "Artist", 200);
        auto t1 = steady_clock::now();
        for (int i = 1; i <= N; i++) sink += (p.searchSong(i) != nullptr);
        auto t2 = steady_clock::now();
        for (int i = N; i >= 1; i--) p.deleteSong(i);  // sondan silmə (worst case)
        auto t3 = steady_clock::now();
        cout << N << " | " << elapsedMs(t0, t1) << " | "
             << elapsedMs(t1, t2) << " | " << elapsedMs(t2, t3) << "\n";
    }
}

// ---------- Menu ----------
int readInt(const string& prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. " << prompt;
    }
    return x;
}

string readLine(const string& prompt) {
    string s;
    cout << prompt;
    cin >> ws;
    getline(cin, s);
    return s;
}

int main() {
    Playlist p;
    int choice;
    do {
        cout << "\n1. Add Song\n2. Delete Song\n3. Search Song\n4. Display Playlist\n"
             << "5. Play Next Song\n6. Count Songs\n7. Exit\n8. Benchmark\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: {
                int id = readInt("ID: ");
                string name = readLine("Name: ");
                string artist = readLine("Artist: ");
                int dur = readInt("Duration (s): ");
                if (p.addSong(id, name, artist, dur)) cout << "Song added successfully.\n";
                else cout << "Error: ID already exists.\n";
                break;
            }
            case 2: {
                int id = readInt("ID: ");
                cout << (p.deleteSong(id) ? "Song deleted.\n" : "Song not found.\n");
                break;
            }
            case 3: {
                int id = readInt("ID: ");
                SongNode* s = p.searchSong(id);
                if (s) cout << "Found: " << s->songName << " by " << s->artist << "\n";
                else cout << "Song not found.\n";
                break;
            }
            case 4: p.displayPlaylist(); break;
            case 5:
                if (!p.playNextSong()) cout << "Playlist is empty.\n";
                break;
            case 6: cout << "Total songs: " << p.countSongs() << "\n"; break;
            case 7: cout << "Goodbye.\n"; break;
            case 8: benchmark(); break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 7);
    return 0;
}
