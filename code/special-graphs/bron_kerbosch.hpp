#pragma once
#include <bits/stdc++.h>
using namespace std;

// Calls report(mask) once for every maximal clique. n <= 64, and bit u of adj[v] is set
// when u and v are neighbours (no loops). Start with P = all vertices.
template <class F>
void maximalCliques(const vector<uint64_t>& adj, uint64_t R, uint64_t P, uint64_t X,
                    F& report) {
    if (!P) {
        if (!X) report(R);
        return;
    }
    int pivot = -1, most = -1;
    for (uint64_t rest = P | X; rest; rest &= rest - 1) {
        int u = __builtin_ctzll(rest), hit = __builtin_popcountll(P & adj[u]);
        if (hit > most) most = hit, pivot = u;
    }
    for (uint64_t todo = P & ~adj[pivot]; todo; todo &= todo - 1) {
        int v = __builtin_ctzll(todo);
        maximalCliques(adj, R | 1ULL << v, P & adj[v], X & adj[v], report);
        P &= ~(1ULL << v);      // every clique with v has been reported
        X |= 1ULL << v;
    }
}
