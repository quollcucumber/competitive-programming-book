#pragma once
#include <bits/stdc++.h>
using namespace std;

// A minimal version of std::vector<int> that also counts how many elements it copied.
struct GrowingArray {
    int* data = nullptr;
    size_t size = 0, capacity = 0;
    long long copies = 0;

    GrowingArray() = default;
    GrowingArray(const GrowingArray&) = delete;  // copying would delete[] the block twice
    GrowingArray& operator=(const GrowingArray&) = delete;
    ~GrowingArray() { delete[] data; }

    void push(int x) {
        if (size == capacity) {
            capacity = max<size_t>(1, 2 * capacity);
            int* bigger = new int[capacity];
            for (size_t i = 0; i < size; i++) bigger[i] = data[i];
            copies += size;
            delete[] data;
            data = bigger;
        }
        data[size++] = x;
    }
};
