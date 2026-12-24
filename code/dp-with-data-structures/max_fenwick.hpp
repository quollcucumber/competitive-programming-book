#pragma once
#include <bits/stdc++.h>
using namespace std;

// Prefix maxima over positions 0..n-1. Values may only grow. Empty prefixes give -INF.
struct MaxFenwick {
    static constexpr long long INF = 4e18;
    vector<long long> t;
    MaxFenwick(int n) : t(n + 1, -INF) {}
    void raise(int i, long long v) {                    // value[i] = max(value[i], v)
        for (i++; i < (int)t.size(); i += i & -i) t[i] = max(t[i], v);
    }
    long long best(int count) const {                   // maximum of positions 0..count-1
        long long r = -INF;
        for (int i = count; i > 0; i -= i & -i) r = max(r, t[i]);
        return r;
    }
};
