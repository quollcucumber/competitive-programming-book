#pragma once
#include <bits/stdc++.h>
using namespace std;

// A minimal vector. Positions are 0-based. pop() needs size > 0.
template <class T>
struct GrowingArray {
    unique_ptr<T[]> data;
    int size = 0, capacity = 0;

    void push(const T& value) {
        if (size == capacity) {
            T saved = value;  // value may live inside data, which is about to move
            capacity = max(1, 2 * capacity);
            unique_ptr<T[]> bigger(new T[capacity]);
            for (int i = 0; i < size; i++) bigger[i] = data[i];
            data = move(bigger);  // frees the old block
            data[size++] = saved;
        } else {
            data[size++] = value;
        }
    }
    void pop() { size--; }  // the slot stays reserved for the next push
    T& operator[](int i) { return data[i]; }
};
