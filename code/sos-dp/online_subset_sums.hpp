#pragma once
#include <bits/stdc++.h>
using namespace std;

// Point updates and subset sums in any order, O(2^(n/2)) each. Needs 0 <= n <= 30.
struct OnlineSubsetSums {
    int low;                    // number of low bits
    int lowMask;
    vector<long long> g;        // g[high | L] = sum of a[high | T] over subsets T of L
    int high;
    OnlineSubsetSums(int n) : low(n / 2), lowMask((1 << low) - 1), g(1 << n, 0) {
        high = (1 << n) - 1 - lowMask;
    }
    void add(int S, long long delta) {              // a[S] += delta
        int H = S & high, L = S & lowMask, missing = lowMask ^ L;
        for (int extra = missing;; extra = (extra - 1) & missing) {
            g[H | L | extra] += delta;              // every low part that contains L
            if (extra == 0) break;
        }
    }
    long long query(int S) const {                  // sum of a[T] over subsets T of S
        int H = S & high, L = S & lowMask;
        long long sum = 0;
        for (int T = H;; T = (T - 1) & H) {         // every high part inside H
            sum += g[T | L];
            if (T == 0) break;
        }
        return sum;
    }
};
