#include "quicksort.h"

#include <parlay/parallel.h>

#include <chrono>
#include <cstdio>
#include <random>

constexpr int ARRAY_SIZE = 100'000'000;
constexpr int RUN_COUNT = 5;

void fillInputs(int sequential[], int parallel[], int size, int seed) {
    std::mt19937 generator(seed);
    std::uniform_int_distribution<int> randomValue(0, 1'000'000'000);
    for (int i = 0; i < size; ++i) {
        int value = randomValue(generator);
        sequential[i] = value;
        parallel[i] = value;
    }
}

double measureSort(Sorter& sorter, int values[], int size) {
    auto start = std::chrono::steady_clock::now();
    sorter.sort(values, size);
    std::chrono::duration<double> elapsed = std::chrono::steady_clock::now() - start;
    return elapsed.count();
}

double measureParallelSort(ParallelSorter& sorter, int values[], int size) {
    double seconds = 0;
    parlay::execute_with_scheduler(4, [&] {
        seconds = measureSort(sorter, values, size);
    });
    return seconds;
}

bool resultsAreCorrect(const int sequential[], const int parallel[], int size) {
    for (int i = 0; i < size; ++i) {
        if (sequential[i] != parallel[i]) {
            return false;
        }
        if (i > 0 && sequential[i - 1] > sequential[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    SequentialSorter sequential;
    ParallelSorter parallel;
    // Два массива по 400 МБ храним вне стека.
    static int sequentialValues[ARRAY_SIZE];
    static int parallelValues[ARRAY_SIZE];
    double sequentialTotal = 0;
    double parallelTotal = 0;

    std::printf("run  seqSeconds  parSeconds\n");
    std::fflush(stdout);
    for (int run = 1; run <= RUN_COUNT; ++run) {
        fillInputs(sequentialValues, parallelValues, ARRAY_SIZE, run);

        double sequentialSeconds, parallelSeconds;
        if (run % 2 == 1) {
            sequentialSeconds = measureSort(sequential, sequentialValues, ARRAY_SIZE);
            parallelSeconds = measureParallelSort(parallel, parallelValues, ARRAY_SIZE);
        } else {
            parallelSeconds = measureParallelSort(parallel, parallelValues, ARRAY_SIZE);
            sequentialSeconds = measureSort(sequential, sequentialValues, ARRAY_SIZE);
        }

        if (!resultsAreCorrect(sequentialValues, parallelValues, ARRAY_SIZE)) {
            std::fprintf(stderr, "Ошибка сортировки в запуске %d\n", run);
            return 1;
        }
        std::printf("%d  %.3f  %.3f\n", run, sequentialSeconds, parallelSeconds);
        std::fflush(stdout);
        sequentialTotal += sequentialSeconds;
        parallelTotal += parallelSeconds;
    }

    std::printf("mean  %.3f  %.3f\n", sequentialTotal / RUN_COUNT, parallelTotal / RUN_COUNT);
    std::printf("speedup  %.3fx\n", sequentialTotal / parallelTotal);
}
