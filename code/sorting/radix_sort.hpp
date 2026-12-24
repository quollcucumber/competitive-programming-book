#pragma once
#include <bits/stdc++.h>
using namespace std;

// Stable sort of a by key(x), where 0 <= key(x) < K. O(n + K).
template <class T, class Key>
vector<T> countingSort(const vector<T>& a, int K, Key key) {
    vector<int> start(K + 1, 0);
    for (const T& x : a) start[key(x) + 1]++;
    for (int k = 0; k < K; k++) start[k + 1] += start[k];
    // now start[k] = how many elements have key < k = first free slot for key k
    vector<T> out(a.size());
    for (const T& x : a) out[start[key(x)]++] = x;
    return out;
}

// Sorts 32-bit unsigned integers as two "digits" of 16 bits each.
void radixSort(vector<uint32_t>& a) {
    for (int shift : {0, 16})                  // least significant digit first
        a = countingSort(a, 1 << 16, [&](uint32_t x) { return int(x >> shift & 65535); });
}
