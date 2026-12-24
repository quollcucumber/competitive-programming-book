#pragma once
#include <bits/stdc++.h>
using namespace std;

// Smallest value on top. Node i has children 2i+1 and 2i+2 and parent (i-1)/2.
template <class T>
struct MinHeap {
    vector<T> h;

    MinHeap() {}
    explicit MinHeap(vector<T> values) : h(move(values)) {  // O(n)
        for (int i = (int)h.size() / 2 - 1; i >= 0; i--) siftDown(i);
    }
    bool empty() const { return h.empty(); }
    const T& top() const { return h[0]; }  // needs a non-empty heap

    void push(const T& x) {
        h.push_back(x);
        siftUp((int)h.size() - 1);
    }
    void pop() {  // needs a non-empty heap
        swap(h[0], h.back());
        h.pop_back();
        siftDown(0);
    }
    void siftUp(int i) {
        while (i > 0 && h[i] < h[(i - 1) / 2]) {
            swap(h[i], h[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    void siftDown(int i) {
        int n = h.size();
        while (2 * i + 1 < n) {
            int c = 2 * i + 1;                        // left child
            if (c + 1 < n && h[c + 1] < h[c]) c++;    // c = the smaller child
            if (!(h[c] < h[i])) break;                // already in order
            swap(h[i], h[c]);
            i = c;
        }
    }
};
