#pragma once
#include <bits/stdc++.h>
using namespace std;

// Non-decreasing b that minimises the sum of |b[i] - a[i]|. Returns {cost, b}.
pair<long long, vector<long long>> monotoneFit(const vector<long long>& a) {
    int n = a.size();
    priority_queue<long long> L;
    vector<long long> b(n);
    long long low = 0;
    for (int i = 0; i < n; i++) {
        L.push(a[i]), L.push(a[i]);
        low += L.top() - a[i];
        L.pop();
        b[i] = L.top();                        // best b[i] if the array ended here
    }
    for (int i = n - 2; i >= 0; i--) b[i] = min(b[i], b[i + 1]);
    return {low, b};
}
