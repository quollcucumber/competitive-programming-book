#pragma once
#include <bits/stdc++.h>
using namespace std;

// Positions are 0-based outside; inside, t uses indices 1..n.
struct Fenwick {
    int n;
    vector<long long> t;  // t[i] = sum of a[i - lowbit(i)], ..., a[i - 1]
    explicit Fenwick(int n) : n(n), t(n + 1, 0) {}
    explicit Fenwick(const vector<long long>& a) : Fenwick((int)a.size()) {
        for (int i = 1; i <= n; i++) {  // O(n) build
            t[i] += a[i - 1];
            int parent = i + (i & -i);
            if (parent <= n) t[parent] += t[i];
        }
    }
    void add(int pos, long long delta) {  // a[pos] += delta
        for (int i = pos + 1; i <= n; i += i & -i) t[i] += delta;
    }
    long long prefix(int cnt) const {  // sum of the first cnt elements
        long long s = 0;
        for (int i = cnt; i > 0; i -= i & -i) s += t[i];
        return s;
    }
    long long sum(int l, int r) const {  // sum over the half-open range [l, r)
        return prefix(r) - prefix(l);
    }
};
