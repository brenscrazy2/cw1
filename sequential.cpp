#include "quicksort.h"

static int partition(int values[], int left, int right) {
    int pivot = values[left + (right - left) / 2];
    int i = left;
    int j = right;

    while (i <= j) {
        while (values[i] < pivot) {
            ++i;
        }
        while (values[j] > pivot) {
            --j;
        }
        if (i >= j) {
            break;
        }
        int saved = values[i];
        values[i] = values[j];
        values[j] = saved;
        ++i;
        --j;
    }
    return j;
}

static void quickSort(int values[], int left, int right) {
    if (left < right) {
        int q = partition(values, left, right);
        quickSort(values, left, q);
        quickSort(values, q + 1, right);
    }
}

void SequentialSorter::sort(int values[], int size) {
    quickSort(values, 0, size - 1);
}
