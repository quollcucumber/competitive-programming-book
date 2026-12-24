#pragma once
#include <bits/stdc++.h>
using namespace std;

// p[i] is point i, all points have the same number of coordinates. For each i, counts the
// j != i with p[j][c] <= p[i][c] for every coordinate c. Uses about 512 * n bytes.
vector<int> countDominatedAll(const vector<vector<int>>& p) {
    const int GROUP = 4096;  // questions answered together
    int n = p.size(), dims = n ? p[0].size() : 0, words = (n + 63) / 64;
    vector<int> ans(n);
    vector<vector<int>> order(dims, vector<int>(n));
    for (int c = 0; c < dims; c++) {
        iota(order[c].begin(), order[c].end(), 0);
        sort(order[c].begin(), order[c].end(),
             [&](int i, int j) { return p[i][c] < p[j][c]; });
    }
    vector<vector<unsigned long long>> row(min(n, GROUP));
    for (int from = 0; from < n; from += GROUP) {
        int to = min(n, from + GROUP);
        for (int i = from; i < to; i++) row[i - from].assign(words, ~0ULL);
        for (int c = 0; c < dims; c++) {
            vector<unsigned long long> seen(words, 0);  // the points passed so far
            for (int a = 0, b = 0; a < n; a = b) {
                while (b < n && p[order[c][b]][c] == p[order[c][a]][c]) {
                    int j = order[c][b++];
                    seen[j >> 6] |= 1ULL << (j & 63);
                }
                for (int k = a; k < b; k++) {
                    int i = order[c][k];
                    if (i < from || i >= to) continue;
                    auto& r = row[i - from];
                    for (int x = 0; x < words; x++) r[x] &= seen[x];
                }
            }
        }
        for (int i = from; i < to; i++) {
            for (auto x : row[i - from]) ans[i] += __builtin_popcountll(x);
            ans[i]--;  // the point itself
        }
    }
    return ans;
}
