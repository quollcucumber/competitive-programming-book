#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    vector<long long> t;
    Fenwick(int n) : t(n + 1, 0) {}
    void add(int i, long long x) {  // a[i] += x, 0-based. i == n is allowed and harmless
        for (i++; i < (int)t.size(); i += i & -i) t[i] += x;
    }
    long long before(int i) const {  // a[0] + ... + a[i-1]
        long long s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};
