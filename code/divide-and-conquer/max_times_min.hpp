#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

// Sum of max * min over all nonempty subarrays of a[lo..hi), modulo MOD.
// Needs 0 <= a[i] < MOD.
long long sumMaxMin(const vector<long long>& a, int lo, int hi) {
    if (hi - lo == 0) return 0;
    if (hi - lo == 1) return a[lo] * a[lo] % MOD;
    int mid = (lo + hi) / 2, m = hi - mid;
    long long total = sumMaxMin(a, lo, mid) + sumMaxMin(a, mid, hi);
    // For the piece a[mid..mid+t]: its max and min, and sums over smaller t.
    vector<long long> mx(m), mn(m), sMax(m + 1), sMin(m + 1), sBoth(m + 1);
    for (int t = 0; t < m; t++) {
        mx[t] = t ? max(mx[t - 1], a[mid + t]) : a[mid];
        mn[t] = t ? min(mn[t - 1], a[mid + t]) : a[mid];
        sMax[t + 1] = (sMax[t] + mx[t]) % MOD;
        sMin[t + 1] = (sMin[t] + mn[t]) % MOD;
        sBoth[t + 1] = (sBoth[t] + mx[t] * mn[t]) % MOD;
    }
    long long big = a[mid - 1], small = a[mid - 1];  // max and min of a[l..mid)
    int p = 0, q = 0;  // for t < p the max is big; for t < q the min is small
    for (int l = mid - 1; l >= lo; l--) {
        big = max(big, a[l]);
        small = min(small, a[l]);
        while (p < m && mx[p] <= big) p++;
        while (q < m && mn[q] >= small) q++;
        int s = min(p, q), e = max(p, q);
        total += big * small % MOD * s % MOD;             // both from the left
        if (p < q) total += small * ((sMax[e] - sMax[s] + MOD) % MOD) % MOD;
        else       total += big * ((sMin[e] - sMin[s] + MOD) % MOD) % MOD;
        total += (sBoth[m] - sBoth[e] + MOD) % MOD;       // both from the right
    }
    return total % MOD;
}
