#pragma once
#include <bits/stdc++.h>
using namespace std;

// Same contract as knapsackBundles, in O(items * capacity).
vector<long long> knapsackQueue(const vector<int>& weight, const vector<long long>& value,
                                const vector<int>& copies, int capacity) {
    vector<long long> best(capacity + 1, 0), next(capacity + 1);
    vector<pair<int, long long>> q(capacity + 1);  // (j, key), keys decreasing
    for (int i = 0; i < (int)weight.size(); i++) {
        int w = weight[i];
        long long v = value[i];
        for (int r = 0; r < w && r <= capacity; r++) {  // weights r, r+w, r+2w, ...
            int head = 0, tail = 0;                     // the queue is q[head..tail-1]
            for (int k = 0; r + (long long)k * w <= capacity; k++) {
                long long key = best[r + k * w] - k * v;
                while (tail > head && q[tail - 1].second <= key) tail--;
                q[tail++] = {k, key};
                if (q[head].first < k - copies[i]) head++;  // would need too many copies
                next[r + k * w] = q[head].second + k * v;
            }
        }
        swap(best, next);
    }
    return best;
}
