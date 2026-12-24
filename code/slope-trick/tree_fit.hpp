#pragma once
#include <bits/stdc++.h>
using namespace std;

// Rooted tree: parent[v] < v for v >= 1, vertex 0 is the root, n >= 1. Chooses b with
// b[v] <= b[parent[v]] and the smallest sum of |b[v] - a[v]|. Returns {cost, b}.
pair<long long, vector<long long>> treeFit(const vector<int>& parent,
                                           const vector<long long>& a) {
    int n = a.size();
    vector<priority_queue<long long>> L(n);
    vector<long long> b(n);
    long long low = 0;
    for (int v = n - 1; v >= 0; v--) {         // all children of v are already in L[v]
        L[v].push(a[v]), L[v].push(a[v]);
        low += L[v].top() - a[v];
        L[v].pop();
        b[v] = L[v].top();
        if (v == 0) break;
        auto &up = L[parent[v]], &mine = L[v];
        if (up.size() < mine.size()) swap(up, mine);
        for (; !mine.empty(); mine.pop()) up.push(mine.top());
    }
    for (int v = 1; v < n; v++) b[v] = min(b[v], b[parent[v]]);
    return {low, b};
}
