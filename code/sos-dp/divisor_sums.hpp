#pragma once
#include <bits/stdc++.h>
using namespace std;

// f has positions 1..n (position 0 is unused).
// f[m] becomes the sum of the old f[d] over all divisors d of m. O(n log log n).
void divisorSums(vector<long long>& f) {
    int n = (int)f.size() - 1;
    vector<bool> composite(n + 1, false);
    for (int p = 2; p <= n; p++) {
        if (composite[p]) continue;
        for (int k = 1; (long long)k * p <= n; k++) {   // increasing: f[k] is already done
            if (k > 1) composite[k * p] = true;
            f[k * p] += f[k];
        }
    }
}

// Inverse of divisorSums.
void undoDivisorSums(vector<long long>& f) {
    int n = (int)f.size() - 1;
    vector<bool> composite(n + 1, false);
    for (int p = 2; p <= n; p++) {
        if (composite[p]) continue;
        for (int k = 2; (long long)k * p <= n; k++) composite[k * p] = true;
        for (int k = n / p; k >= 1; k--) f[k * p] -= f[k];  // decreasing: undo in reverse
    }
}
