#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bipartite-matching/hopcroft_karp.hpp"

// Call after g.solve(). coverL[a] and coverR[b] mark a smallest vertex cover.
// The unmarked vertices form a largest independent set.
struct Cover { vector<char> coverL, coverR; };
Cover minVertexCover(const HopcroftKarp& g) {
    int L = g.matchL.size(), R = g.matchR.size();
    vector<char> reachedL(L, 0), reachedR(R, 0);
    vector<int> stack;
    for (int a = 0; a < L; a++)
        if (g.matchL[a] == -1) { reachedL[a] = 1; stack.push_back(a); }
    while (!stack.empty()) {
        int a = stack.back();
        stack.pop_back();
        for (int b : g.adj[a]) if (!reachedR[b]) {
            reachedR[b] = 1;
            int next = g.matchR[b];           // exists, or the matching was not maximum
            if (!reachedL[next]) { reachedL[next] = 1; stack.push_back(next); }
        }
    }
    for (char& x : reachedL) x = !x;
    return {reachedL, reachedR};
}
