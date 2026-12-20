#include <cassert>
#include <iostream>
#include <vector>

// [left, right) aralığında right sərhədi daxil deyil.
void mergeSortRange(std::vector<int>& values, std::vector<int>& buffer,
                    std::size_t left, std::size_t right) {
    // Boş və tək elementli aralıqlar artıq sıralanmışdır.
    if (right - left <= 1) return;

    const std::size_t middle = left + (right - left) / 2;
    mergeSortRange(values, buffer, left, middle);
    mergeSortRange(values, buffer, middle, right);

    std::size_t i = left;
    std::size_t j = middle;
    std::size_t next = left;

    // Bərabər qiymətlərdə sol tərəfi seçmək ilkin sıranı qoruyur.
    while (i < middle && j < right) {
        if (values[i] <= values[j]) {
            buffer[next++] = values[i++];
        } else {
            buffer[next++] = values[j++];
        }
    }
    while (i < middle) buffer[next++] = values[i++];
    while (j < right) buffer[next++] = values[j++];

    for (std::size_t k = left; k < right; ++k) values[k] = buffer[k];
}

void mergeSort(std::vector<int>& values) {
    // Bütün rekursiv çağırışlarda eyni köməkçi massivdən istifadə edirik.
    // Vaxt Θ(n log n), köməkçi yaddaş Θ(n).
    std::vector<int> buffer(values.size());
    mergeSortRange(values, buffer, 0, values.size());
}

int main() {
    std::vector<int> empty;
    mergeSort(empty);
    assert(empty.empty());

    std::vector<int> single{5};
    mergeSort(single);
    assert(single.front() == 5);

    std::vector<int> values{7, 4, 4, 0, -2};
    mergeSort(values);
    assert((values == std::vector<int>{-2, 0, 4, 4, 7}));
    mergeSort(values);
    assert((values == std::vector<int>{-2, 0, 4, 4, 7}));
    for (int value : values) std::cout << value << ' ';
    std::cout << '\n';
}
