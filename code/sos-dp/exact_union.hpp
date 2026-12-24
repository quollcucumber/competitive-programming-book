#pragma once
#include <bits/stdc++.h>
using namespace std;

// Uses subsetSums and undoSubsetSums from above. Needs n <= 30 and mod < 2^31.
// sets[i] are masks below 2^n. ans[S] = number of ways to pick a (possibly empty)
// group of positions i whose sets have union exactly S, modulo mod.
vector<long long> countByUnion(const vector<int>& sets, int n, long long mod) {
    vector<long long> f(1 << n, 0);
    for (int s : sets) f[s]++;
    subsetSums(f);                                   // f[S] = sets that fit inside S
    vector<long long> pow2(sets.size() + 1, 1 % mod);
    for (size_t i = 1; i < pow2.size(); i++) pow2[i] = pow2[i - 1] * 2 % mod;
    for (auto& x : f) x = pow2[x];                   // groups with union inside S
    undoSubsetSums(f);                               // groups with union exactly S
    for (auto& x : f) x = (x % mod + mod) % mod;
    return f;
}
