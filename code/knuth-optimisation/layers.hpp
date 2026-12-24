#pragma once
#include <bits/stdc++.h>
using namespace std;

// Cut positions 0..n-1 into exactly k non-empty blocks, 1 <= k <= n, minimum total cost.
// cost(j, i) is the cost of block j..i-1 and satisfies the quadrangle inequality.
template <class Cost>
long long cutIntoBlocksKnuth(int n, int k, Cost cost) {
    vector<long long> prev(n + 1), cur(n + 1);
    vector<int> opt(n + 2, 0);        // of the previous layer, then of this one
    for (int i = 1; i <= n; i++) prev[i] = cost(0, i);
    for (int t = 2; t <= k; t++) {
        opt[n + 1] = n - 1;                 // no limit from the right for i = n
        for (int i = n; i >= t; i--) {      // opt[i+1] is new, opt[i] is still old
            int from = max(t - 1, opt[i]), to = min(i - 1, opt[i + 1]);
            cur[i] = LLONG_MAX;
            for (int j = from; j <= to; j++) {
                long long value = prev[j] + cost(j, i);
                if (value < cur[i]) cur[i] = value, opt[i] = j;
            }
        }
        swap(prev, cur);
    }
    return prev[n];
}
