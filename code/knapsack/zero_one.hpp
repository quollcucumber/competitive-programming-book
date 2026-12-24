#pragma once
#include <bits/stdc++.h>
using namespace std;

// Each item at most once. weight[i] >= 0, capacity >= 0.
// Returns best[c] = largest total value with total weight at most c, 0 <= c <= capacity.
vector<long long> knapsack01(const vector<int>& weight, const vector<long long>& value,
                             int capacity) {
    vector<long long> best(capacity + 1, 0);
    for (int i = 0; i < (int)weight.size(); i++)
        for (int c = capacity; c >= weight[i]; c--)  // downwards: item i used once
            best[c] = max(best[c], best[c - weight[i]] + value[i]);
    return best;
}

// Indices of one best choice for the full capacity, in increasing order.
vector<int> knapsack01Items(const vector<int>& weight, const vector<long long>& value,
                            int capacity) {
    int n = weight.size();
    vector<long long> best(capacity + 1, 0);
    vector<vector<bool>> took(n, vector<bool>(capacity + 1, false));
    for (int i = 0; i < n; i++)
        for (int c = capacity; c >= weight[i]; c--)
            if (best[c - weight[i]] + value[i] > best[c]) {
                best[c] = best[c - weight[i]] + value[i];
                took[i][c] = true;
            }
    vector<int> items;
    for (int i = n - 1, c = capacity; i >= 0; i--)
        if (took[i][c]) { items.push_back(i); c -= weight[i]; }
    reverse(items.begin(), items.end());
    return items;
}
