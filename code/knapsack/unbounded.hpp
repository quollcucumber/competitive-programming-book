#pragma once
#include <bits/stdc++.h>
using namespace std;

// Every item may be used any number of times. weight[i] >= 1, capacity >= 0.
// Returns best[c] = largest total value with total weight at most c.
vector<long long> knapsackUnbounded(const vector<int>& weight,
                                    const vector<long long>& value, int capacity) {
    vector<long long> best(capacity + 1, 0);
    for (int i = 0; i < (int)weight.size(); i++)
        for (int c = weight[i]; c <= capacity; c++)  // upwards: item i can be reused
            best[c] = max(best[c], best[c - weight[i]] + value[i]);
    return best;
}
