#include <iostream>
#include <string>
#include <chrono>
#include <ctime>

using namespace std;
using namespace std::chrono;

string nowString() {
    time_t t = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&t));
    return string(buf);
}

struct ActionNode {
    int actionID;
    string actionName;
    string time;
    ActionNode* next;

    ActionNode(int id, const string& name, const string& tm)
        : actionID(id), actionName(name), time(tm), next(nullptr) {}
};

class UndoStack {
private:
    ActionNode* top;
    int count;

public:
    UndoStack() : top(nullptr), count(0) {}

    UndoStack(const UndoStack&) = delete;
    UndoStack& operator=(const UndoStack&) = delete;

    ~UndoStack() {
        while (top != nullptr) {
            ActionNode* t = top;
            top = top->next;
            delete t;
        }
    }

    void pushAction(int id, const string& name, const string& tm) {
        ActionNode* n = new ActionNode(id, name, tm);
        n->next = top;  // yeni element təpəyə qoyulur
        top = n;
        count++;
    }

    bool undoAction(string& undoneName) {
        if (top == nullptr) return false;
        ActionNode* t = top;
        undoneName = t->actionName;
        top = top->next;
        delete t;
        count--;
        return true;
    }

    const ActionNode* currentAction() const { return top; }

    void displayHistory() const {
        cout << "--- History (TOP first) ---\n";
        if (top == nullptr) { cout << "(empty)\n"; return; }
        for (ActionNode* t = top; t != nullptr; t = t->next)
            cout << "[" << t->actionID << "] " << t->actionName << " @ " << t->time << "\n";
    }

    int countActions() const { return count; }
};

// ---------- Benchmark ----------
static double elapsedMs(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

void benchmark() {
    int sizes[] = {100, 1000, 10000};
    cout << "\nOperations | Push (ms) | Pop (ms)\n";
    for (int N : sizes) {
        UndoStack s;
        string tmp;
        auto t0 = steady_clock::now();
        for (int i = 1; i <= N; i++) s.pushAction(i, "Action", "00:00:00");
        auto t1 = steady_clock::now();
        for (int i = 1; i <= N; i++) s.undoAction(tmp);
        auto t2 = steady_clock::now();
        cout << N << " | " << elapsedMs(t0, t1) << " | " << elapsedMs(t1, t2) << "\n";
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
    UndoStack s;
    int nextID = 1;
    int choice;
    do {
        cout << "\n1. Perform Action\n2. Undo Action\n3. View Current Action\n"
             << "4. Display Full History\n5. Exit\n6. Benchmark\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: {
                string name = readLine("Action name: ");
                s.pushAction(nextID++, name, nowString());
                cout << "Action performed.\n";
                break;
            }
            case 2: {
                string name;
                if (s.undoAction(name)) cout << "Undo: " << name << "\n";
                else cout << "Nothing to undo.\n";
                break;
            }
            case 3: {
                const ActionNode* c = s.currentAction();
                if (c) cout << "Current: " << c->actionName << " @ " << c->time << "\n";
                else cout << "No actions.\n";
                break;
            }
            case 4: s.displayHistory(); break;
            case 5: cout << "Goodbye.\n"; break;
            case 6: benchmark(); break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);
    return 0;
}
