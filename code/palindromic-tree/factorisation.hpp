#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "palindromic-tree/eertree.hpp"

// best[i] = smallest number of palindromes that s[0..i) can be cut into. O(n log n).
vector<int> fewestPalindromes(const string& s) {
    int n = s.size();
    Eertree t;
    vector<int> diff(2), series(2), viaSeries(2), best(n + 1, n + 1);
    best[0] = 0;
    for (int i = 1; i <= n; i++) {
        if (t.add(s[i - 1])) {
            int v = t.last, u = t.link[v];
            diff.push_back(t.len[v] - t.len[u]);
            series.push_back(diff[v] == diff[u] ? series[u] : u);
            viaSeries.push_back(0);
        }
        for (int v = t.last; t.len[v] > 0; v = series[v]) {
            // Start of the shortest palindrome in this group:
            viaSeries[v] = best[i - t.len[series[v]] - diff[v]];
            int u = t.link[v];
            if (diff[v] == diff[u])             // the others were seen diff[v] ago
                viaSeries[v] = min(viaSeries[v], viaSeries[u]);
            best[i] = min(best[i], viaSeries[v] + 1);
        }
    }
    return best;
}
