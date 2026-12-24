#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many "add v to a[l..r)" updates first, then all final values at once.
struct Difference1D {
    vector<long long> d;                       // one spare slot, so d[r] exists for r == n
    Difference1D(int n) : d(n + 1, 0) {}
    void add(int l, int r, long long v) {      // 0 <= l <= r <= n
        d[l] += v;
        d[r] -= v;
    }
    vector<long long> values() const {
        vector<long long> a(d.size() - 1);
        long long running = 0;
        for (size_t i = 0; i < a.size(); i++) a[i] = running += d[i];
        return a;
    }
};
