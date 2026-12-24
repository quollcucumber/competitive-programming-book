#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "lazy-propagation/add_min_count.hpp"
#include "lazy-propagation/lazy_segtree.hpp"

// p is a permutation. Number of subarrays whose values are consecutive integers.
long long countConsecutiveBlocks(const vector<int>& p) {
    int n = p.size();
    vector<AddMinCount::S> start(n);
    for (int l = 0; l < n; l++) start[l] = {l, 1};  // slack(l) = max - min + l
    LazySegTree<AddMinCount> slack(start);
    vector<int> big, small;  // stacks of positions: suffix maxima and suffix minima
    long long total = 0;
    for (int r = 0; r < n; r++) {
        while (!big.empty() && p[big.back()] < p[r]) {
            int i = big.back(); big.pop_back();
            int from = big.empty() ? 0 : big.back() + 1;
            slack.update(from, i + 1, p[r] - p[i]);  // their maximum rises to p[r]
        }
        big.push_back(r);
        while (!small.empty() && p[small.back()] > p[r]) {
            int i = small.back(); small.pop_back();
            int from = small.empty() ? 0 : small.back() + 1;
            slack.update(from, i + 1, p[i] - p[r]);  // their minimum drops to p[r]
        }
        small.push_back(r);
        total += slack.query(0, r + 1).cnt;  // the minimum is r, reached at l = r
    }
    return total;
}
