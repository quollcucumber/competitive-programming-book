#pragma once
#include <bits/stdc++.h>
using namespace std;

// Given f[1..n], returns F with F[x] = sum of f[d] over all divisors d of x. O(n log n).
vector<long long> sumOverDivisors(const vector<long long>& f) {
    int n = (int)f.size() - 1;  // f[0] is ignored
    vector<long long> F(n + 1, 0);
    for (int d = 1; d <= n; d++)
        for (long long x = d; x <= n; x += d) F[x] += f[d];
    return F;
}

// The inverse: given F, recovers f. O(n log n).
vector<long long> undoSumOverDivisors(vector<long long> F) {
    int n = (int)F.size() - 1;
    for (int d = 1; d <= n; d++)  // F[d] is already equal to f[d] here
        for (long long x = 2LL * d; x <= n; x += d) F[x] -= F[d];
    return F;
}
