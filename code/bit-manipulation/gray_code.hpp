#pragma once
#include <bits/stdc++.h>
using namespace std;

// The i-th Gray code. gray(i) and gray(i + 1) differ in exactly one bit.
unsigned gray(unsigned i) { return i ^ i >> 1; }

unsigned grayInverse(unsigned g) {
    unsigned i = 0;
    for (; g > 0; g >>= 1) i ^= g;
    return i;
}

// The smallest |target - (sum of a subset of a)|. Needs a.size() <= 30. O(2^n) steps.
long long closestSubsetSum(const vector<long long>& a, long long target) {
    long long sum = 0, best = abs(target);  // start with the empty subset
    for (unsigned i = 1; i < 1u << a.size(); i++) {
        int changed = __builtin_ctz(i);
        bool nowInside = gray(i) >> changed & 1;
        sum += nowInside ? a[changed] : -a[changed];
        best = min(best, abs(target - sum));
    }
    return best;
}
