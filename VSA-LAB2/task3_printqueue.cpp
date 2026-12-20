#include <iostream>
#include <string>
#include <chrono>

using namespace std;
using namespace std::chrono;

struct PrintJobNode {
    int jobID;
    string studentName;
    int pages;
    PrintJobNode* next;

    PrintJobNode(int id, const string& name, int pg)
        : jobID(id), studentName(name), pages(pg), next(nullptr) {}
};

class PrintQueue {
private:
    PrintJobNode* front;
    PrintJobNode* rear;
    int count;

public:
    PrintQueue() : front(nullptr), rear(nullptr), count(0) {}

    PrintQueue(const PrintQueue&) = delete;
    PrintQueue& operator=(const PrintQueue&) = delete;

    ~PrintQueue() {
        while (front != nullptr) {
            PrintJobNode* t = front;
            front = front->next;
            delete t;
        }
    }

    void enqueue(int id, const string& name, int pages) {
        PrintJobNode* n = new PrintJobNode(id, name, pages);
        if (rear == nullptr) front = rear = n;
        else { rear->next = n; rear = n; }
        count++;
    }

    bool dequeue(string& printedName) {
        if (front == nullptr) return false;
        PrintJobNode* t = front;
        printedName = t->studentName;
        front = front->next;
        if (front == nullptr) rear = nullptr;  // növbə boşaldı
        delete t;
        count--;
        return true;
    }

    const PrintJobNode* peek() const { return front; }

    void displayQueue() const {
        cout << "FRONT\n";
        if (front == nullptr) cout << "(empty)\n";
        for (PrintJobNode* t = front; t != nullptr; t = t->next)
            cout << t->studentName << " - " << t->pages << " pages (Job " << t->jobID << ")\n";
        cout << "REAR\n";
    }

    int countJobs() const { return count; }
};

// ---------- Benchmark ----------
static double elapsedMs(steady_clock::time_point a, steady_clock::time_point b) {
    return duration<double, milli>(b - a).count();
}

void benchmark() {
    int sizes[] = {100, 1000, 10000};
    volatile int sink = 0;
    cout << "\nN | Enqueue (ms) | Dequeue (ms) | Peek (ms)\n";
    for (int N : sizes) {
        PrintQueue q;
        string tmp;
        auto t0 = steady_clock::now();
        for (int i = 1; i <= N; i++) q.enqueue(i, "Student", 5);
        auto t1 = steady_clock::now();
        for (int i = 1; i <= N; i++) sink += q.peek()->pages;
        auto t2 = steady_clock::now();
        for (int i = 1; i <= N; i++) q.dequeue(tmp);
        auto t3 = steady_clock::now();
        cout << N << " | " << elapsedMs(t0, t1) << " | "
             << elapsedMs(t2, t3) << " | " << elapsedMs(t1, t2) << "\n";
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
    PrintQueue q;
    int nextID = 1;
    int choice;
    do {
        cout << "\n1. Add Print Job\n2. Print Next Job\n3. View Next Job\n"
             << "4. Display Queue\n5. Count Jobs\n6. Exit\n7. Benchmark\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: {
                string name = readLine("Student name: ");
                int pages = readInt("Pages: ");
                q.enqueue(nextID++, name, pages);
                cout << "Job added.\n";
                break;
            }
            case 2: {
                string name;
                if (q.dequeue(name)) cout << name << " printed successfully.\n";
                else cout << "Queue is empty.\n";
                break;
            }
            case 3: {
                const PrintJobNode* j = q.peek();
                if (j) cout << "Next: " << j->studentName << " - " << j->pages << " pages\n";
                else cout << "Queue is empty.\n";
                break;
            }
            case 4: q.displayQueue(); break;
            case 5: cout << "Total jobs: " << q.countJobs() << "\n"; break;
            case 6: cout << "Goodbye.\n"; break;
            case 7: benchmark(); break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);
    return 0;
}
