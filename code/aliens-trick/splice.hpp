#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "aliens-trick/penalty.hpp"
#include "monotone-queue-smawk/online_convex.hpp"

// Cuts 0..n into exactly k blocks, 1 <= k <= n, with the smallest total cost, and
// returns the gaps 0 = g[0] < g[1] < ... < g[k] = n. cost(j, i) is an integer and
// satisfies the quadrangle inequality. lo and hi bound the penalty as in exactly().
// (n+1) * (total cost + n * |L|) must fit in long long for the L in [lo, hi] we try.
template <class Cost>
vector<int> cutExactly(int n, int k, long long lo, long long hi, Cost cost) {
    // Optimal path for penalty L. tie = 1: fewest blocks, tie = -1: most blocks.
    auto path = [&](long long L, int tie) {
        vector<int> from, gaps{n};
        auto scaled = [&](int j, int i) { return (cost(j, i) + L) * (n + 1) + tie; };
        lineBreaks(n, scaled, &from);
        while (gaps.back() != 0) gaps.push_back(from[gaps.back()]);
        reverse(gaps.begin(), gaps.end());
        return gaps;
    };
    auto solve = [&](long long L) {
        vector<int> g = path(L, 1);
        long long total = 0;
        for (size_t s = 1; s < g.size(); s++) total += cost(g[s - 1], g[s]) + L;
        return pair<long long, long long>(total, g.size() - 1);
    };
    long long L = exactly(k, lo, hi, solve).second;
    vector<int> u = path(L, 1), v = path(L, -1);
    if ((int)u.size() == k + 1) return u;
    int shift = int(v.size()) - 1 - k;          // v has this many blocks too many
    int s = 0;
    while (u[s + 1] <= v[s + 1 + shift]) s++;   // stop where a jump of u covers one of v
    vector<int> g(u.begin(), u.begin() + s + 1);
    g.insert(g.end(), v.begin() + s + 1 + shift, v.end());
    return g;
}
