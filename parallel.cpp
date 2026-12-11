#include "quicksort.h"

#include <parlay/parallel.h>

constexpr int BLOCK_SIZE = 1 << 14;

void swapValues(int& first, int& second) {
    int saved = first;
    first = second;
    second = saved;
}

int partitionBlock(int values[], int size, int pivot) {
    int left = 0;
    int right = size - 1;
    while (left <= right) {
        while (left <= right && values[left] < pivot) {
            ++left;
        }
        while (left <= right && values[right] > pivot) {
            --right;
        }
        if (left <= right) {
            swapValues(values[left], values[right]);
            ++left;
            --right;
        }
    }
    return left;
}

void swapRanges(int first[], int second[], int count) {
    if (count <= BLOCK_SIZE) {
        for (int i = 0; i < count; ++i) {
            swapValues(first[i], second[i]);
        }
        return;
    }
    int middle = count / 2;
    parlay::par_do(
        [&] { swapRanges(first, second, middle); },
        [&] { swapRanges(first + middle, second + middle, count - middle); }
    );
}

int partitionBlocks(int values[], int size, int pivot) {
    if (size <= BLOCK_SIZE) {
        return partitionBlock(values, size, pivot);
    }

    int middle = size / 2;
    int leftCount, rightCount;
    parlay::par_do(
        [&] { leftCount = partitionBlocks(values, middle, pivot); },
        [&] { rightCount = partitionBlocks(values + middle, size - middle, pivot); }
    );

    int largeInLeft = middle - leftCount;
    int pairs = (largeInLeft < rightCount) ? largeInLeft : rightCount;
    swapRanges(values + leftCount, values + middle + rightCount - pairs, pairs);
    return leftCount + rightCount;
}

int parallelPartition(int values[], int size, int pivotIndex) {
    int pivot = values[pivotIndex];
    swapValues(values[pivotIndex], values[size - 1]);
    int split = partitionBlocks(values, size - 1, pivot);
    swapValues(values[split], values[size - 1]);
    return split;
}

void parallelQuickSort(int values[], int size) {
    if (size <= BLOCK_SIZE) {
        SequentialSorter sequential;
        sequential.sort(values, size);
        return;
    }

    int pivotIndex = (size - 1) / 2;
    int split = parallelPartition(values, size, pivotIndex);
    parlay::par_do(
        [&] { parallelQuickSort(values, split); },
        [&] { parallelQuickSort(values + split + 1, size - split - 1); }
    );
}

void ParallelSorter::sort(int values[], int size) {
    parallelQuickSort(values, size);
}
