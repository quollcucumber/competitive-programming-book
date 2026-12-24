#pragma once
#include <bits/stdc++.h>
using namespace std;

// Cut positions 0..n-1 into exactly k non-empty blocks, 1 <= k <= n, with the
// smallest total cost. cost(j, i) is the cost of the block j, j+1, ..., i-1
// and must satisfy the quadrangle inequality.
template <class Cost>
struct BlockDP {
    int n;
    Cost cost;
    vector<long long> prev, cur;   // best cost of the first i positions

    // Fill cur[lo..hi], knowing that every best j lies in [optLo, optHi].
    void solve(int lo, int hi, int optLo, int optHi) {
        if (lo > hi) return;
        int mid = (lo + hi) / 2, best = -1;
        for (int j = optLo; j <= min(mid - 1, optHi); j++) {
            long long value = prev[j] + cost(j, mid);
            if (best == -1 || value < cur[mid]) cur[mid] = value, best = j;
        }
        solve(lo, mid - 1, optLo, best);
        solve(mid + 1, hi, best, optHi);
    }
    long long run(int k) {
        prev.assign(n + 1, 0);
        cur.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) prev[i] = cost(0, i);     // one block
        for (int t = 2; t <= k; t++) {
            solve(t, n, t - 1, n - 1);  // t blocks need i >= t, and j >= t - 1
            swap(prev, cur);
        }
        return prev[n];
    }
};
template <class Cost>
long long cutIntoBlocks(int n, int k, Cost cost) {
    return BlockDP<Cost>{n, cost, {}, {}}.run(k);
}
