#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "persistent-segment-tree/persistent_count.hpp"

struct RangeKth {
    vector<long long> keys;             // the distinct values, sorted
    PersistentCount pc;
    vector<int> root{0};                // root[i] = multiset of a[0..i-1]

    explicit RangeKth(const vector<long long>& a) : keys(sorted(a)), pc(keys.size()) {
        for (long long v : a) root.push_back(pc.insert(root.back(), rankOf(v)));
    }
    static vector<long long> sorted(vector<long long> v) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        return v;
    }
    int rankOf(long long v) const {     // number of distinct values < v
        return lower_bound(keys.begin(), keys.end(), v) - keys.begin();
    }

    // k-th smallest of a[l..r-1], where 0 <= k < r - l.
    long long kth(int l, int r, int k) const {
        return keys[pc.kth({root[r]}, {root[l]}, k)];
    }
    // How many of a[l..r-1] are < v.
    int countLess(int l, int r, long long v) const {
        int key = rankOf(v);
        return pc.countLess(root[r], key) - pc.countLess(root[l], key);
    }
};
