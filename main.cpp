#include "quicksort.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>
#include <utility>

bool sortsCorrectly(Sorter& algorithm, int values[], int size) {
    int* expected = new int[size];
    std::copy(values, values + size, expected);
    std::sort(expected, expected + size);

    algorithm.sort(values, size);
    bool correct = std::equal(values, values + size, expected);
    delete[] expected;
    return correct;
}

void reportResult(const std::string& name, bool passed, int& failedCount) {
    if (passed) {
        std::cout << "[ПРОШЁЛ] " << name << '\n';
    } else {
        std::cout << "[УПАЛ] " << name << '\n';
        ++failedCount;
    }
}

int runTests(Sorter& algorithm) {
    int failedCount = 0;
    int subrange[] = {99, 3, 1, 2, -99};
    const int expectedSubrange[] = {99, 1, 2, 3, -99};
    algorithm.sort(subrange + 1, 3);
    reportResult("Сортируется только участок [3, 1, 2], крайние элементы 99 и -99 сохраняются",
                 std::equal(subrange, subrange + 5, expectedSubrange), failedCount);
    algorithm.sort(nullptr, 0);
    reportResult("Сортировка пустого массива завершается без ошибки", true, failedCount);

    int single[] = {7};
    reportResult("Массив из одного элемента сохраняет число 7", sortsCorrectly(algorithm, single, 1), failedCount);
    int ascendingPair[] = {1, 2};
    reportResult("Упорядоченная пара [1, 2] сохраняет порядок", sortsCorrectly(algorithm, ascendingPair, 2), failedCount);
    int descendingPair[] = {2, 1};
    reportResult("Пара [2, 1] превращается в [1, 2]", sortsCorrectly(algorithm, descendingPair, 2), failedCount);
    int extremes[] = {0, INT_MAX, -1, INT_MIN, INT_MAX};
    reportResult("INT_MIN оказывается в начале массива, оба INT_MAX — в конце",
                 sortsCorrectly(algorithm, extremes, 5), failedCount);

    constexpr int testSize = 100000;
    int values[testSize];
    std::fill(values, values + testSize, 7);
    reportResult("Все 100 000 одинаковых элементов сохраняют значение 7",
                 sortsCorrectly(algorithm, values, testSize), failedCount);
    for (int i = 0; i < testSize; ++i) {
        values[i] = i % 2;
    }
    reportResult("Чередующиеся нули и единицы сортируются в две группы по 50 000, нули идут первыми",
                 sortsCorrectly(algorithm, values, testSize), failedCount);
    for (int i = 0; i < testSize; ++i) {
        values[i] = i;
    }
    reportResult("Числа от 0 до 99 999 сохраняют возрастающий порядок",
                 sortsCorrectly(algorithm, values, testSize), failedCount);
    for (int i = 0; i < testSize; ++i) {
        values[i] = testSize - 1 - i;
    }
    reportResult("Числа от 99 999 до 0 выстраиваются по возрастанию",
                 sortsCorrectly(algorithm, values, testSize), failedCount);
    // Ставим в середину разные значения, в том числе минимум и максимум.
    int middle = (testSize - 1) / 2;
    const std::pair<int, const char*> pivotCases[] = {
        {0, "максимум массива"},
        {17000, "больше примерно 83% элементов"},
        {50000, "делит массив почти пополам"},
        {83000, "меньше примерно 83% элементов"},
        {99999, "минимум массива"}
    };
    for (const auto& [pivotIndex, description] : pivotCases) {
        for (int i = 0; i < testSize; ++i) {
            values[i] = testSize - 1 - i;
        }
        std::swap(values[middle], values[pivotIndex]);
        std::string name = "Первый опорный элемент " + std::to_string(values[middle]) + " (" + description + ")";
        reportResult(name, sortsCorrectly(algorithm, values, testSize), failedCount);
    }

    std::srand(42);
    const std::pair<int, const char*> randomCases[] = {
        {16383, "на один элемент меньше размера блока"},
        {16384, "ровно размер блока"},
        {16385, "на один элемент больше размера блока"},
        {1048583, "большой массив, размер не кратен размеру блока"}
    };
    for (const auto& [size, description] : randomCases) {
        int* randomValues = new int[size];
        for (int i = 0; i < size; ++i) {
            randomValues[i] = std::rand() % 10001 - 5000;
        }
        std::string name = "Случайные числа с повторами, размер " + std::to_string(size) + " (" + description + ")";
        reportResult(name, sortsCorrectly(algorithm, randomValues, size), failedCount);
        delete[] randomValues;
    }
    return failedCount;
}

int main() {
    SequentialSorter sequential;
    ParallelSorter parallel;
    std::cout << "Последовательная сортировка\n";
    int failedCount = runTests(sequential);
    std::cout << "\nПараллельная сортировка\n";
    failedCount += runTests(parallel);
    if (failedCount > 0) {
        std::cout << "Провалено тестов: " << failedCount << '\n';
        return 1;
    }
    std::cout << "Все тесты seq и par прошли.\n";
}
