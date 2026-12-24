#pragma once
#include <bits/stdc++.h>
using namespace std;

// p is a permutation of 0..n-1. A move {i, j, k} sends the value at position i to j,
// the one at j to k, and the one at k to i. Returns false if p cannot be sorted;
// otherwise moves holds at most n-2 moves that sort it.
bool sortByRotations(vector<int> p, vector<array<int, 3>>& moves) {
    int n = p.size();
    moves.clear();
    for (int i = 0; i + 2 < n; i++) {
        int j = find(p.begin(), p.end(), i) - p.begin();
        if (j == i) continue;
        int k = (j == i + 1) ? i + 2 : i + 1;  // any third position after i
        moves.push_back({j, i, k});
        int atI = p[i];
        p[i] = p[j];
        p[j] = p[k];
        p[k] = atI;
    }
    return is_sorted(p.begin(), p.end());  // only the last two can be wrong
}
