#include <cassert>
#include <iostream>
#include <optional>
#include <vector>

// Giriş artan sıra ilə düzülməlidir. Təkrar dəyərlərdə ilk indeks qaytarılır.
std::optional<std::size_t> binarySearch(const std::vector<int>& values, int target) {
    std::size_t left = 0;
    std::size_t right = values.size();

    // Axtarış sahəsini hər addımda yarıya endiririk: O(log n).
    // Aralıq [left, right) formasındadır. Əlavə yaddaş Θ(1)-dir.
    while (left < right) {
        const std::size_t middle = left + (right - left) / 2;
        if (values[middle] < target) {
            left = middle + 1;
        } else {
            // Orta qiymət uyğun gəlsə belə, daha solda eyni qiymət ola bilər.
            right = middle;
        }
    }

    if (left < values.size() && values[left] == target) return left;
    return std::nullopt;
}

int main() {
    const std::vector<int> values{-3, 0, 4, 4, 9};
    assert(!binarySearch({}, 4));
    assert(binarySearch({5}, 5) == 0);
    assert(binarySearch(values, -3) == 0);
    assert(binarySearch(values, 9) == 4);
    assert(!binarySearch(values, 10));
    assert(!binarySearch(values, 3));

    const auto index = binarySearch(values, 4);
    assert(index == 2);
    if (index) std::cout << "4-un ilk indeksi: " << *index << '\n';
}
