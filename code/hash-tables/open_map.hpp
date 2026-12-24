#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "hash-tables/safe_hash.hpp"

// Map from 64-bit keys to int with linear probing. Missing keys read as 0.
// At most maxKeys different keys may be present at any one time.
struct OpenMap {
    vector<uint64_t> key;
    vector<int> value;
    vector<char> used;
    int mask;

    explicit OpenMap(int maxKeys) {
        int cap = 2;
        while (cap < 2 * maxKeys) cap *= 2;  // at least half of the slots stay empty
        key.resize(cap);
        value.resize(cap);
        used.resize(cap);
        mask = cap - 1;
    }
    int home(uint64_t k) const { return SafeHash()(k) & mask; }
    int locate(uint64_t k) const {  // the slot holding k, or the empty slot where it belongs
        int i = home(k);
        while (used[i] && key[i] != k) i = (i + 1) & mask;
        return i;
    }
    bool contains(uint64_t k) const { return used[locate(k)]; }
    int& operator[](uint64_t k) {
        int i = locate(k);
        if (!used[i]) {
            used[i] = 1;
            key[i] = k;
            value[i] = 0;
        }
        return value[i];
    }
    void erase(uint64_t k) {
        int hole = locate(k);
        if (!used[hole]) return;
        for (int j = (hole + 1) & mask; used[j]; j = (j + 1) & mask) {
            // The key in slot j may fill the hole if its home is not after the hole,
            // that is, if it has walked at least as far as from the hole to j.
            if (((j - home(key[j])) & mask) >= ((j - hole) & mask)) {
                key[hole] = key[j];
                value[hole] = value[j];
                hole = j;
            }
        }
        used[hole] = 0;
    }
};
