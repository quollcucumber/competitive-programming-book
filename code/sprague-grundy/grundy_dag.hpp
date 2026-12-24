#pragma once
#include <bits/stdc++.h>
using namespace std;

// Smallest number >= 0 that is not in vals.
int mexOf(const vector<int>& vals) {
    int k = vals.size();
    vector<char> seen(k + 1, 0);  // k values cannot cover all of 0..k
    for (int x : vals) if (x <= k) seen[x] = 1;
    int m = 0;
    while (seen[m]) m++;
    return m;
}

// Grundy number of every position. next[v] lists the moves from v; no cycles.
vector<int> grundyNumbers(const vector<vector<int>>& next) {
    vector<int> g(next.size(), -1);
    auto solve = [&](auto&& self, int v) -> int {
        if (g[v] != -1) return g[v];
        vector<int> vals;
        for (int u : next[v]) vals.push_back(self(self, u));
        return g[v] = mexOf(vals);
    };
    for (int v = 0; v < (int)next.size(); v++) solve(solve, v);
    return g;
}

// Tokens stand on token[0..k-1]; a turn moves one of them. Returns {i, u}: moving token i
// to u wins. Returns {-1, -1} if the position is lost.
pair<int, int> winningTokenMove(const vector<vector<int>>& next, const vector<int>& g,
                                const vector<int>& token) {
    int x = 0;
    for (int v : token) x ^= g[v];
    for (int i = 0; i < (int)token.size(); i++)
        for (int u : next[token[i]])
            if ((x ^ g[token[i]] ^ g[u]) == 0) return {i, u};
    return {-1, -1};
}
