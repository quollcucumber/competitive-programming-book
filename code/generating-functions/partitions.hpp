#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "polynomial-operations/log_exp.hpp"

// p[0..n]: number of partitions of each integer, O(n sqrt n).
vector<ll> partitionsPentagonal(int n) {
    vector<ll> p(n + 1);
    p[0] = 1;
    for (int i = 1; i <= n; i++) {
        ll sum = 0;
        for (int k = 1; k * (3 * k - 1) / 2 <= i; k++) {
            ll term = p[i - k * (3 * k - 1) / 2];
            int other = k * (3 * k + 1) / 2;
            if (other <= i) term += p[i - other];
            sum += k % 2 ? term : -term;
        }
        p[i] = (sum % MOD + MOD) % MOD;
    }
    return p;
}

// count[s] = number of different item types of size s (count[0] is ignored).
// Result[t] = number of multisets of items with total size t, 0 <= t < count.size().
vector<ll> multisets(const vector<ll>& count) {
    int n = count.size();
    vector<ll> inv(n + 1, 1), logarithmSum(n);
    for (int i = 2; i <= n; i++) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;
    for (int s = 1; s < n; s++)
        for (int j = 1; j * s < n; j++)          // ln 1/(1 - x^s) = sum of x^(js) / j
            logarithmSum[j * s] = (logarithmSum[j * s] + count[s] * inv[j]) % MOD;
    return exponential(logarithmSum, n);
}
