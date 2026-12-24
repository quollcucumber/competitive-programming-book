#pragma once
#include <bits/stdc++.h>
using namespace std;

// Orders of the values a (all different) whose neighbouring differences |a - b| add up
// to at most limit, modulo mod. O(n^2 * limit) time.
long long countSmoothOrders(vector<int> a, int limit, long long mod) {
    int n = a.size();
    if (n <= 1) return limit >= 0 ? 1 % mod : 0;
    if (limit < 0) return 0;
    sort(a.begin(), a.end());
    // f[j][e][s]: j blocks, e of the two ends of the whole row are fixed, cost s so far.
    using Table = vector<array<vector<long long>, 3>>;
    array<vector<long long>, 3> zero;
    zero.fill(vector<long long>(limit + 1, 0));
    Table f(n + 2, zero);
    f[0][0][0] = 1 % mod;
    for (int i = 0; i < n; i++) {
        long long step = i ? a[i] - a[i - 1] : 0;
        Table g(n + 2, zero);
        for (int j = 0; j <= i; j++) for (int e = 0; e <= 2; e++) {
            long long rise = step * max(0, 2 * j - e);  // every open end pays for the step
            for (int s = 0; s + rise <= limit; s++) {
                long long w = f[j][e][s];
                if (w == 0) continue;
                auto add = [&](int blocks, int ends, long long ways) {
                    if (ways <= 0) return;
                    long long& to = g[blocks][ends][s + rise];
                    to = (to + w * ways) % mod;
                };
                add(j + 1, e, j + 1 - e);  // new block, not at an end of the row
                add(j, e, 2 * j - e);  // on an open end, which stays open
                if (j >= 2) add(j - 1, e, j - 1);         // merge two neighbouring blocks
                if (e < 2) add(j + 1, e + 1, 2 - e);      // new block at an end of the row
                if (e < 2 && j >= 1) add(j, e + 1, 2 - e);  // on a block, closing the row
            }
        }
        f = g;
    }
    long long total = 0;
    for (long long w : f[1][2]) total += w;
    return total % mod;
}
