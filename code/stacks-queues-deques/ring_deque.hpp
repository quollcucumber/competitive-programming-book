#pragma once
#include <bits/stdc++.h>
using namespace std;

// Deque with room for at least maxSize elements. The front has position 0.
// The caller must not push beyond maxSize or pop when empty.
template <class T>
struct RingDeque {
    vector<T> slot;
    int head = 0, count = 0, mask;  // elements sit in slots head, head+1, ... (cyclic)

    explicit RingDeque(int maxSize) {
        int cap = 1;
        while (cap < maxSize) cap *= 2;
        slot.resize(cap);
        mask = cap - 1;  // cap is a power of two, so x & mask equals x mod cap
    }
    T& operator[](int i) { return slot[(head + i) & mask]; }
    void pushBack(const T& x) { slot[(head + count++) & mask] = x; }
    void pushFront(const T& x) {
        head = (head - 1) & mask;  // from slot 0 this wraps round to slot cap-1
        slot[head] = x;
        count++;
    }
    T popBack() { return slot[(head + --count) & mask]; }
    T popFront() {
        T x = slot[head];
        head = (head + 1) & mask;
        count--;
        return x;
    }
};
