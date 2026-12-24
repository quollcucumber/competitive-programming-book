#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "top-trees/static_top_tree.hpp"

// Number of nonempty connected sets of switched-on vertices, modulo a prime.
struct ConnectedSetsRule {
    static constexpr long long MOD = 998244353;
    struct Cluster { long long a, b, c, d; };  // factor = a*x + b, count = c*x + d
    vector<char> on;                           // index 0 unused

    Cluster edge(int v) const {
        if (on[v]) return {1, 1, 1, 0};
        return {0, 1, 0, 0};
    }
    Cluster compress(const Cluster& p, const Cluster& q) const {
        return {p.a * q.a % MOD, (p.a * q.b + p.b) % MOD,
                (p.c * q.a + q.c) % MOD, (p.c * q.b + p.d + q.d) % MOD};
    }
    Cluster rake(const Cluster& p, const Cluster& q) const {
        long long factor = (q.a + q.b) % MOD, count = (q.c + q.d) % MOD;
        return {p.a * factor % MOD, p.b * factor % MOD, p.c, (p.d + count) % MOD};
    }
    static long long answer(const Cluster& c) { return (c.c + c.d) % MOD; }
};
