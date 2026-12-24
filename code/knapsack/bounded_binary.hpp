#pragma once
#include <bits/stdc++.h>
using namespace std;

// Item i may be used 0..copies[i] times. weight[i] >= 1, capacity >= 0.
// Returns best[c] = largest total value with total weight at most c.
vector<long long> knapsackBundles(const vector<int>& weight, const vector<long long>& value,
                                  const vector<int>& copies, int capacity) {
    vector<long long> best(capacity + 1, 0);
    for (int i = 0; i < (int)weight.size(); i++) {
        int left = min(copies[i], capacity / weight[i]);  // more can never fit
        for (int size = 1; left > 0; size *= 2) {
            int take = min(size, left);  // bundles 1, 2, 4, ..., then the remainder
            left -= take;
            int w = take * weight[i];    // at most capacity, so no overflow
            long long v = take * value[i];
            for (int c = capacity; c >= w; c--) best[c] = max(best[c], best[c - w] + v);
        }
    }
    return best;
}
