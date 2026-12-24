#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "randomised-algorithms/shuffle.hpp"

// Compares the contents of parts of an array, ignoring the order.
struct MultisetHash {
    vector<unsigned long long> pre;  // pre[i]: sum of the labels of the first i elements

    MultisetHash(const vector<int>& a) : pre(a.size() + 1, 0) {
        unordered_map<int, unsigned long long> label;
        for (int x : a) if (!label.count(x)) label[x] = rng();
        for (size_t i = 0; i < a.size(); i++) pre[i + 1] = pre[i] + label[a[i]];
    }
    // Is a[l1..r1) a rearrangement of a[l2..r2)? A wrong "yes" has probability at most
    // n / 2^64 for each question; "no" is always right.
    bool same(int l1, int r1, int l2, int r2) const {
        return pre[r1] - pre[l1] == pre[r2] - pre[l2];
    }
};
