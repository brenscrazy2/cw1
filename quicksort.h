#pragma once

class Sorter {
public:
    virtual void sort(int values[], int size) = 0;
    virtual ~Sorter() = default;
};

class SequentialSorter : public Sorter {
public:
    void sort(int values[], int size) override;
};

class ParallelSorter : public Sorter {
public:
    void sort(int values[], int size) override;
};
