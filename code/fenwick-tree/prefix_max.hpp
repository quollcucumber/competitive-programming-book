#pragma once
#include <bits/stdc++.h>
using namespace std;

// Values may only grow. Everything starts at the lowest long long.
struct FenwickMax {
    int n;
    vector<long long> t;
    explicit FenwickMax(int n) : n(n), t(n + 1, LLONG_MIN) {}
    void raise(int pos, long long x) {  // a[pos] = max(a[pos], x)
        for (int i = pos + 1; i <= n; i += i & -i) t[i] = max(t[i], x);
    }
    long long prefixMax(int cnt) const {  // max of the first cnt elements
        long long best = LLONG_MIN;
        for (int i = cnt; i > 0; i -= i & -i) best = max(best, t[i]);
        return best;
    }
};
