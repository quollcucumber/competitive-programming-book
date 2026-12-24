#pragma once
#include <bits/stdc++.h>
using namespace std;

// Signs s[1..n] (+1 or -1; s[0] is unused) that make |sum of s[k] * k^2| minimal.
vector<int> squareSigns(int n) {
    int m = n < 16 ? n : 8 + n % 8;  // solved by trying everything
    long long best = LLONG_MAX;
    int bestMask = 0;
    for (int mask = 0; mask < 1 << m; mask++) {
        long long sum = 0;
        for (int k = 1; k <= m; k++) sum += (mask >> (k - 1) & 1) ? k * k : -k * k;
        if (abs(sum) < best) best = abs(sum), bestMask = mask;
    }
    vector<int> s(n + 1);
    for (int k = 1; k <= m; k++) s[k] = (bestMask >> (k - 1) & 1) ? 1 : -1;
    const int block[8] = {1, -1, -1, 1, -1, 1, 1, -1};
    for (int k = m + 1; k <= n; k++) s[k] = block[(k - m - 1) % 8];
    return s;
}
