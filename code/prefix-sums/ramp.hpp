#pragma once
#include <bits/stdc++.h>
using namespace std;

// Each update adds 1, 2, 3, ..., r-l to a[l], a[l+1], ..., a[r-1].
struct RampUpdates {
    vector<long long> d;                       // differences of the differences
    RampUpdates(int n) : d(n + 2, 0) {}
    void add(int l, int r) {                   // 0 <= l <= r <= n
        d[l] += 1;                             // the slope becomes 1 from l on
        d[r] -= r - l + 1;                     // drop from r-l to 0, and slope back to 0
        d[r + 1] += r - l;
    }
    vector<long long> values() const {
        vector<long long> a(d.size() - 2);
        long long slope = 0, value = 0;
        for (size_t i = 0; i < a.size(); i++) {
            slope += d[i];
            value += slope;
            a[i] = value;
        }
        return a;
    }
};
