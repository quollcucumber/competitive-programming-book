#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "ntt/ntt.hpp"

// t[1..n]: rooted trees on i unlabelled vertices, children unordered. O(n^2), n < MOD.
vector<ll> rootedTrees(int n) {
    vector<ll> t(n + 2), s(n + 2);               // s[k] = sum over d | k of d * t[d]
    t[1] = 1;
    for (int i = 1; i <= n; i++) {
        for (int k = i; k <= n; k += i) s[k] = (s[k] + i * t[i]) % MOD;
        ll sum = 0;                              // s[1..i] is final from here on
        for (int k = 1; k <= i; k++) sum = (sum + s[k] * t[i + 1 - k]) % MOD;
        t[i + 1] = sum * power(i, MOD - 2) % MOD;
    }
    t.resize(n + 1);
    return t;
}
