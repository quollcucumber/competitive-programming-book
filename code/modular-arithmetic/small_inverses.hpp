#pragma once
#include <bits/stdc++.h>
using namespace std;

// inv[i] for 1 <= i <= n, where p is prime and n < p < 2^31. inv[0] is unused.
vector<long long> inversesUpTo(int n, long long p) {
    vector<long long> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = (p - p / i) * inv[p % i] % p;
    return inv;
}
