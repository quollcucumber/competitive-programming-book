#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "inverse.hpp"

// Levels 0..n. One try at level i leads to i + 1 with probability up[i] (mod a prime,
// not 0) and otherwise to level fall[i] <= i. Expected tries to get from 0 to n.
long long expectedTries(const vector<long long>& up, const vector<int>& fall,
                        long long mod) {
    int n = up.size();
    vector<long long> total(n + 1, 0);       // total[i] = expected tries from 0 to i
    for (int i = 0; i < n; i++) {
        long long redo = (total[i] - total[fall[i]] + mod) % mod;    // fall[i] back to i
        long long miss = (1 - up[i] + mod) % mod;
        long long step = (1 + miss * redo) % mod * inverse(up[i], mod) % mod;
        total[i + 1] = (total[i] + step) % mod;
    }
    return total[n];
}
