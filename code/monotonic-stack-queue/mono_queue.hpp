#pragma once
#include <bits/stdc++.h>
using namespace std;

// A queue of numbers that knows its minimum. Give every number an index;
// indices must be pushed in increasing order.
struct MinQueue {
    deque<pair<int, long long>> dq;  // (index, value), values strictly increasing
    void push(int i, long long x) {
        while (!dq.empty() && dq.back().second >= x) dq.pop_back();
        dq.push_back({i, x});
    }
    void dropBefore(int i) {         // forget everything with index < i
        while (!dq.empty() && dq.front().first < i) dq.pop_front();
    }
    long long min() const { return dq.front().second; }  // must not be empty
};

// Minimum of every window of k neighbours, 1 <= k <= n.
vector<long long> windowMinima(const vector<long long>& a, int k) {
    MinQueue q;
    vector<long long> out;
    for (int r = 0; r < (int)a.size(); r++) {
        q.push(r, a[r]);
        q.dropBefore(r - k + 1);
        if (r >= k - 1) out.push_back(q.min());
    }
    return out;
}
