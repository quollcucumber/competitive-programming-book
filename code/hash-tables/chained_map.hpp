#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "hash-tables/safe_hash.hpp"

// Map from 64-bit keys to int, with chaining. Missing keys read as 0.
struct ChainedMap {
    struct Node { uint64_t key; int value, next; };
    vector<Node> pool;   // all entries, in order of insertion
    vector<int> bucket;  // index of the first entry of each chain, or -1

    ChainedMap() : bucket(8, -1) {}
    int find(uint64_t key) const {  // index in pool, or -1
        int e = bucket[slotOf(key)];
        while (e != -1 && pool[e].key != key) e = pool[e].next;
        return e;
    }
    int& operator[](uint64_t key) {  // the reference dies at the next insertion
        int e = find(key);
        if (e == -1) {
            if (pool.size() == bucket.size()) grow();
            e = pool.size();
            pool.push_back({key, 0, -1});
            attach(e);
        }
        return pool[e].value;
    }
    void grow() {
        bucket.assign(2 * bucket.size(), -1);
        for (int e = 0; e < (int)pool.size(); e++) attach(e);
    }
    void attach(int e) {  // put entry e at the start of its chain
        int s = slotOf(pool[e].key);
        pool[e].next = bucket[s];
        bucket[s] = e;
    }
    int slotOf(uint64_t key) const { return SafeHash()(key) & (bucket.size() - 1); }
};
