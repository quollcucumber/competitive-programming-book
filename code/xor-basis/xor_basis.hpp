#pragma once
#include <bits/stdc++.h>
using namespace std;

struct XorBasis {
    static const int BITS = 60;     // values are in [0, 2^BITS)
    long long vec[BITS] = {};       // vec[b] is 0 or has highest bit b
    int rank = 0;

    long long reduce(long long x) const {  // 0 exactly when x can be made
        for (int b = BITS - 1; b >= 0; b--)
            if ((x >> b & 1) && vec[b]) x ^= vec[b];
        return x;
    }
    bool insert(long long x) {  // false if x could be made already
        x = reduce(x);
        if (x == 0) return false;
        vec[63 - __builtin_clzll(x)] = x;
        rank++;
        return true;
    }
    long long maxXor(long long start = 0) const {  // largest start ^ (something makeable)
        for (int b = BITS - 1; b >= 0; b--) start = max(start, start ^ vec[b]);
        return start;
    }
};
