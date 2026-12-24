#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "prefix-function/automaton.hpp"

// T(0) = x, T(1) = y, T(i) = T(i-1) + T(i-2). x and y are single letters.
// Number of occurrences of p in T(steps), modulo 1e9+7.
long long countInFibonacciWord(char x, char y, const string& p, int steps) {
    const long long M = 1'000'000'007;
    auto go = buildAutomaton(p);
    int m = p.size();
    // to[k] = state after reading T(i) from state k, hits[k] = matches seen on the way
    auto single = [&](char ch) {
        vector<int> to(m + 1);
        vector<long long> hits(m + 1);
        for (int k = 0; k <= m; k++) to[k] = go[k][ch - 'a'], hits[k] = to[k] == m;
        return make_pair(to, hits);
    };
    auto older = single(x), newer = single(y);
    if (steps == 0) return older.second[0];
    for (int i = 2; i <= steps; i++) {
        auto next = newer;
        for (int k = 0; k <= m; k++) {
            int mid = newer.first[k];                     // state after T(i-1)
            next.first[k] = older.first[mid];             // then read T(i-2)
            next.second[k] = (newer.second[k] + older.second[mid]) % M;
        }
        older = move(newer);
        newer = move(next);
    }
    return newer.second[0];
}
