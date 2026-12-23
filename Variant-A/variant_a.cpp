#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Request {
    std::string fin;
    int urgency;
    int time;
};

bool comesFirst(const std::vector<Request>& requests, int left, int right) {
    const Request& a = requests[left];
    const Request& b = requests[right];
    if (a.urgency != b.urgency) return a.urgency > b.urgency;
    if (a.time != b.time) return a.time < b.time;
    return left < right;
}

class ArraySystem {
public:
    explicit ArraySystem(const std::vector<Request>& data) : requests(data) {
        waiting.reserve(data.size());
        history.reserve(data.size());
    }
    void add(int id) {
        std::size_t first = 0;
        std::size_t last = waiting.size();
        while (first < last) {
            const std::size_t middle = first + (last - first) / 2;
            if (comesFirst(requests, id, waiting[middle])) {
                first = middle + 1;
            } else {
                last = middle;
            }
        }
        waiting.insert(waiting.begin() + first, id);
        history.push_back(id);
    }
    int serve() {
        if (waiting.empty()) return -1;
        const int id = waiting.back();
        waiting.pop_back();
        return id;
    }
    std::vector<int> findHistory(const std::string& fin) const {
        std::vector<int> matches;
        for (auto it = history.rbegin(); it != history.rend(); ++it) {
            if (requests[*it].fin == fin) matches.push_back(*it);
        }
        return matches;
    }
private:
    const std::vector<Request>& requests;
    std::vector<int> waiting;
    std::vector<int> history;
};

class HeapHashSystem {
public:
    explicit HeapHashSystem(const std::vector<Request>& data)
        : requests(data), slots(data.size() * 2 + 1, -1), previous(data.size(), -1) {
        heap.reserve(data.size());
    }
    void add(int id) {
        // Yeni xeste gelende cedvel lazim olduqda boyudulur.
        if (previous.size() < requests.size()) previous.resize(requests.size(), -1);
        if (requests.size() * 2 >= slots.size()) rehash(requests.size() * 4 + 1);
        const std::size_t slot = findSlot(requests[id].fin);
        previous[id] = slots[slot];
        slots[slot] = id;
        heap.push_back(id);
        std::size_t child = heap.size() - 1;
        while (child > 0) {
            const std::size_t parent = (child - 1) / 2;
            if (!comesFirst(requests, heap[child], heap[parent])) break;
            std::swap(heap[child], heap[parent]);
            child = parent;
        }
    }
    int serve() {
        if (heap.empty()) return -1;
        const int id = heap.front();
        heap.front() = heap.back();
        heap.pop_back();
        std::size_t parent = 0;
        while (parent * 2 + 1 < heap.size()) {
            const std::size_t left = parent * 2 + 1;
            const std::size_t right = left + 1;
            std::size_t best = left;
            if (right < heap.size() && comesFirst(requests, heap[right], heap[left])) {
                best = right;
            }
            if (!comesFirst(requests, heap[best], heap[parent])) break;
            std::swap(heap[best], heap[parent]);
            parent = best;
        }
        return id;
    }
    std::vector<int> findHistory(const std::string& fin) const {
        std::vector<int> matches;
        for (int id = slots[findSlot(fin)]; id != -1; id = previous[id]) {
            matches.push_back(id);
        }
        return matches;
    }
private:
    void rehash(std::size_t newSize) {
        std::vector<int> old(newSize, -1);
        old.swap(slots);
        for (int head : old) {
            if (head != -1) slots[findSlot(requests[head].fin)] = head;
        }
    }

    std::size_t findSlot(const std::string& fin) const {
        std::uint64_t hash = 0;
        for (unsigned char letter : fin) hash = hash * 131 + letter;
        std::size_t slot = hash % slots.size();
        while (slots[slot] != -1 && requests[slots[slot]].fin != fin) {
            slot = (slot + 1) % slots.size();
        }
        return slot;
    }
    const std::vector<Request>& requests;
    std::vector<int> heap;
    std::vector<int> slots;
    std::vector<int> previous;
};

template <class System>
void check(const std::vector<Request>& input, const std::vector<int>& expected,
           const std::string& fin = "", const std::vector<int>& history = {}) {
    System system(input);
    for (int id = 0; id < static_cast<int>(input.size()); ++id) system.add(id);
    for (int id : expected) {
        if (system.serve() != id) throw std::runtime_error("Priority order test failed");
    }
    if (system.serve() != -1) throw std::runtime_error("Empty queue test failed");
    if (system.findHistory(fin) != history) throw std::runtime_error("History test failed");
}

template <class System>
void runTests() {
    check<System>({}, {});
    check<System>({{"A", 1, 0}}, {0}, "A", {0});
    check<System>({{"A", 1, 0}, {"A", 10, 1}}, {1, 0}, "A", {1, 0});
    check<System>({{"A", 5, 1}, {"B", 5, -1}, {"C", 5, -1}}, {1, 2, 0});
    check<System>({{"A", 1, 0}, {"B", 5, 1}, {"C", 10, 2}}, {2, 1, 0});
    check<System>({{"A", 10, 0}, {"B", 5, 1}, {"C", 1, 2}}, {0, 1, 2});
    check<System>({{"A", 2, 0}, {"F", 2, 1}}, {0, 1}, "F", {1});
}

struct Result { double addMs; double searchMs; double serveMs; std::uint64_t checksum; };

template <class System>
Result measure(const std::vector<Request>& input, const std::vector<std::string>& queries) {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;
    System system(input);
    std::uint64_t checksum = 0;
    const auto begin = Clock::now();
    for (int id = 0; id < static_cast<int>(input.size()); ++id) system.add(id);
    const auto afterAdd = Clock::now();
    for (const auto& fin : queries) {
        for (int id : system.findHistory(fin)) checksum = checksum * 31 + id + 1;
        checksum = checksum * 31;
    }
    const auto afterSearch = Clock::now();
    for (int id = system.serve(); id != -1; id = system.serve()) {
        checksum = checksum * 31 + id + 1;
    }
    const auto end = Clock::now();
    return {Milliseconds(afterAdd - begin).count(), Milliseconds(afterSearch - afterAdd).count(),
            Milliseconds(end - afterSearch).count(), checksum};
}

void printResult(int size, const char* name, const Result& result) {
    const double total = result.addMs + result.searchMs + result.serveMs;
    std::cout << size << ',' << name << ',' << result.addMs << ',' << result.searchMs
              << ',' << result.serveMs << ',' << total << '\n';
}

void runBenchmark() {
    runTests<ArraySystem>();
    runTests<HeapHashSystem>();
    std::cerr << "7 tests passed for each system.\n";
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "N,system,add_ms,search_1000_ms,serve_ms,total_ms\n";
    std::mt19937 random(42);
    std::uniform_int_distribution<int> urgency(1, 10);
    for (int size : {1000, 10000, 100000}) {
        std::vector<Request> requests;
        std::vector<std::string> queries;
        requests.reserve(size);
        for (int id = 0; id < size; ++id) {
            requests.push_back({"SIM" + std::to_string(id % (size / 2)),
                                urgency(random), id / 3});
        }
        std::uniform_int_distribution<int> pickFin(0, size / 2 - 1);
        for (int i = 0; i < 1000; ++i) {
            if (i % 5 == 0) queries.push_back("ABSENT");
            else queries.push_back("SIM" + std::to_string(pickFin(random)));
        }
        const Result array = measure<ArraySystem>(requests, queries);
        const Result heapHash = measure<HeapHashSystem>(requests, queries);
        if (array.checksum != heapHash.checksum) {
            throw std::runtime_error("The two systems returned different results");
        }
        printResult(size, "sorted_array", array);
        printResult(size, "heap_hash", heapHash);
    }
}

// Bos ve ya sehv girisde yeniden sorusur. Giris bitende false qaytarir.
bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt << std::flush;
    return static_cast<bool>(std::getline(std::cin, out));
}

bool readFin(std::string& fin) {
    while (readLine("FIN (7 simvol): ", fin)) {
        bool ok = fin.size() == 7;
        for (char& c : fin) {
            const unsigned char u = static_cast<unsigned char>(c);
            if (!std::isalnum(u)) ok = false;
            c = static_cast<char>(std::toupper(u));
        }
        if (ok) return true;
        std::cout << "Sehv FIN. 7 herf/reqem daxil edin.\n";
    }
    return false;
}

bool readUrgency(int& urgency) {
    std::string line;
    while (readLine("Tecililik (1-10): ", line)) {
        for (int i = 1; i <= 10; ++i) {
            if (line == std::to_string(i)) { urgency = i; return true; }
        }
        std::cout << "1-den 10-a qeder reqem yazin.\n";
    }
    return false;
}

int main() {
    std::vector<Request> requests;
    std::vector<bool> served;
    HeapHashSystem system(requests);
    int waiting = 0;
    std::string choice;

    while (readLine("\n1) Yeni xeste\n2) Novbeti xesteni qebul et\n3) Tarixce (FIN)\n"
                    "4) Gozleyenlerin sayi\n5) Suret testi\n0) Cixis\nSecim: ", choice)) {
        if (choice == "0") break;
        if (choice == "1") {
            std::string fin;
            int urgency = 0;
            if (!readFin(fin) || !readUrgency(urgency)) break;
            const int id = static_cast<int>(requests.size());
            requests.push_back({fin, urgency, id});  // vaxt = qeydiyyat sirasi
            served.push_back(false);
            system.add(id);
            ++waiting;
            std::cout << "Qeydiyyata alindi. Qeyd No: " << id + 1 << '\n';
        } else if (choice == "2") {
            const int id = system.serve();
            if (id == -1) { std::cout << "Novbe bosdur.\n"; continue; }
            served[id] = true;
            --waiting;
            std::cout << "Qebul edilir: " << requests[id].fin
                      << " (tecililik " << requests[id].urgency << ")\n";
        } else if (choice == "3") {
            std::string fin;
            if (!readFin(fin)) break;
            const std::vector<int> ids = system.findHistory(fin);
            if (ids.empty()) std::cout << "Tarixce tapilmadi.\n";
            for (int id : ids) {
                std::cout << "Qeyd No " << id + 1 << ": tecililik " << requests[id].urgency
                          << (served[id] ? ", qebul edilib\n" : ", gozleyir\n");
            }
        } else if (choice == "4") {
            std::cout << "Gozleyen: " << waiting << '\n';
        } else if (choice == "5") {
            runBenchmark();
        } else {
            std::cout << "Bele secim yoxdur.\n";
        }
    }
}
