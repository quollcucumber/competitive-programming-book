#pragma once
#include <bits/stdc++.h>
using namespace std;

// A fixed random 64-bit number for every id in 0..n-1.
vector<uint64_t> randomTags(int n) {
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    vector<uint64_t> tag(n);
    for (auto& t : tag) t = rng();
    return tag;
}

// Compares subarrays of a as multisets. Needs 0 <= a[i] < values.
struct MultisetCompare {
    vector<uint64_t> prefix;  // prefix[i] = sum of the tags of a[0..i-1], modulo 2^64

    MultisetCompare(const vector<int>& a, int values) : prefix(a.size() + 1) {
        vector<uint64_t> tag = randomTags(values);
        for (size_t i = 0; i < a.size(); i++) prefix[i + 1] = prefix[i] + tag[a[i]];
    }
    // Do a[l1..r1-1] and a[l2..r2-1] hold the same values the same number of times?
    bool same(int l1, int r1, int l2, int r2) const {
        return prefix[r1] - prefix[l1] == prefix[r2] - prefix[l2];
    }
};

// Number of non-empty subarrays in which every value occurs an even number of times.
long long countAllEven(const vector<int>& a, int values) {
    vector<uint64_t> tag = randomTags(values), seen{0};
    uint64_t x = 0;  // xor of the tags of the values with an odd count so far
    for (int v : a) seen.push_back(x ^= tag[v]);
    sort(seen.begin(), seen.end());
    long long pairs = 0;
    for (size_t i = 0, j = 0; i < seen.size(); i = j) {
        while (j < seen.size() && seen[j] == seen[i]) j++;
        pairs += (long long)(j - i) * (j - i - 1) / 2;  // equal prefixes in pairs
    }
    return pairs;
}
