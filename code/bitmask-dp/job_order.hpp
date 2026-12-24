#pragma once
#include <bits/stdc++.h>
using namespace std;

// Jobs run one after another. Job i takes t[i] and costs w[i] >= 0 for each unit of
// time by which it finishes after its deadline e[i]. Returns the smallest total cost.
long long cheapestOrder(const vector<int>& t, const vector<int>& e, const vector<int>& w) {
    int n = t.size();
    vector<long long> best(1 << n, LLONG_MAX), time(1 << n, 0);
    best[0] = 0;
    for (int S = 1; S < 1 << n; S++) {
        int low = __builtin_ctz(S);              // time[S] = sum of t over S
        time[S] = time[S & (S - 1)] + t[low];
        for (int i = 0; i < n; i++)
            if (S >> i & 1)                      // job i is the last one of S
                best[S] = min(best[S], best[S ^ 1 << i]
                                       + w[i] * max(0LL, time[S] - e[i]));
    }
    return best[(1 << n) - 1];
}
