#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "aho-corasick/aho_corasick.hpp"

// Strings of length len over the first sigma letters that contain no word, mod 1e9+7.
long long countAvoiding(const AhoCorasick& ac, int len, int sigma) {
    const long long M = 1'000'000'007;
    int S = ac.go.size();
    vector<char> bad(S);
    for (int v = 0; v < S; v++) bad[v] = !ac.wordsAt[v].empty() || ac.out[v];
    vector<long long> ways(S, 0), next;
    ways[0] = 1;
    for (int step = 0; step < len; step++) {
        next.assign(S, 0);
        for (int v = 0; v < S; v++) if (ways[v])
            for (int c = 0; c < sigma; c++) {
                int u = ac.go[v][c];
                if (!bad[u]) next[u] = (next[u] + ways[v]) % M;
            }
        ways.swap(next);
    }
    return accumulate(ways.begin(), ways.end(), 0LL) % M;
}
