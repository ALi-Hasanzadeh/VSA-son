#include <algorithm>
#include <stdexcept>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

// Bu layihə tədris üçün yazılıb. FIN dəyərləri sintetikdir.
struct Request {
    std::string fin;
    int urgency;       // 1 ən aşağı, 10 ən yüksək təcililikdir.
    int time;          // Simulyasiya vaxtı. Bir neçə müraciətin vaxtı eyni ola bilər.
};

// ID müraciətin giriş siyahısındakı indeksidir. Vaxtlar da eynidirsə,
// daha kiçik ID əvvəldən daxil olan müraciəti göstərir.
bool comesFirst(const std::vector<Request>& requests, int left, int right) {
    const Request& a = requests[left];
    const Request& b = requests[right];
    if (a.urgency != b.urgency) return a.urgency > b.urgency;
    if (a.time != b.time) return a.time < b.time;
    return left < right;
}

// Birinci yanaşma: sıralanmış massiv və xətti tarixçə axtarışı.
class ArraySystem {
public:
    explicit ArraySystem(const std::vector<Request>& data) : requests(data) {
        waiting.reserve(data.size());
        history.reserve(data.size());
    }

    void add(int id) {
        // Ən təcili müraciəti massivin sonunda saxlayırıq.
        // İkili axtarış yeri tez tapır, amma insert elementləri sürüşdürə bilər.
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
        // Son qeydiyyatdan geriyə gedirik. Nəticə də həmin ardıcıllıqda olacaq.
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

// İkinci yanaşma: maksimum heap və açıq ünvanlamalı heş cədvəli.
class HeapHashSystem {
public:
    explicit HeapHashSystem(const std::vector<Request>& data)
        : requests(data), slots(data.size() * 2 + 1, -1), previous(data.size(), -1) {
        heap.reserve(data.size());
    }

    void add(int id) {
        const std::size_t slot = findSlot(requests[id].fin);
        // Eyni FIN üçün ən yeni qeydi xanada, əvvəlkiləri zəncirdə saxlayırıq.
        // Xəstəyə xidmət göstəriləndə onun tarixçəsi silinmir.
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

        // Son elementi kökə gətirdik. İndi onu üstün olan övladla dəyişirik.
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
    std::size_t findSlot(const std::string& fin) const {
        // Sadə polinom heşi. Toqquşma zamanı növbəti xanaya keçirik.
        // Xananın uyğunluğunu heşlə yox, FIN-in özü ilə müəyyən edirik.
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
    // add() hər qeyd üçün bir dəfə çağırılır. Eyni FIN bir neçə qeyddə ola bilər.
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
    check<System>({}, {});                                                // 1. Bos sistem
    check<System>({{"A", 1, 0}}, {0}, "A", {0});                          // 2. Tek qeyd
    check<System>({{"A", 1, 0}, {"A", 10, 1}}, {1, 0}, "A", {1, 0});      // 3. Eyni FIN
    check<System>({{"A", 5, 1}, {"B", 5, -1}, {"C", 5, -1}}, {1, 2, 0});  // 4. Vaxt ve beraberlik
    check<System>({{"A", 1, 0}, {"B", 5, 1}, {"C", 10, 2}}, {2, 1, 0});   // 5. Artan prioritet
    check<System>({{"A", 10, 0}, {"B", 5, 1}, {"C", 1, 2}}, {0, 1, 2});   // 6. Azalan prioritet
    check<System>({{"A", 2, 0}, {"F", 2, 1}}, {0, 1}, "F", {1});          // 7. Hes toqqusmasi
}

struct Result {
    double addMs;
    double searchMs;
    double serveMs;
    std::uint64_t checksum;
};

template <class System>
Result measure(const std::vector<Request>& input, const std::vector<std::string>& queries) {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;
    // Ayrılma və məlumat generasiyası vaxt bölgüsünə daxil edilmir.
    System system(input);
    std::uint64_t checksum = 0;
    const auto begin = Clock::now();
    for (int id = 0; id < static_cast<int>(input.size()); ++id) system.add(id);
    const auto afterAdd = Clock::now();

    // Nəticələrdən istifadə edirik ki, kompilyator işi ixtisar etməsin.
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

int main() {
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
            // Hər sintetik FIN üçün iki müraciət, hər üç qeyd üçün bir vaxt.
            requests.push_back({"SIM" + std::to_string(id % (size / 2)),
                                urgency(random), id / 3});
        }
        std::uniform_int_distribution<int> pickFin(0, size / 2 - 1);
        for (int i = 0; i < 1000; ++i) {
            // Eyni sorğular hər iki sistemə verilir. Hər beşinci FIN bazada yoxdur.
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
