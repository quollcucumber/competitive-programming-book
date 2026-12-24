#pragma once
#include <bits/stdc++.h>
using namespace std;

// Merge piles two at a time until one is left; merging x and y costs x + y.
// Returns the smallest total cost (0 if there are fewer than two piles).
long long cheapestMerging(const vector<long long>& piles) {
    priority_queue<long long, vector<long long>, greater<>> pq(piles.begin(), piles.end());
    long long cost = 0;
    while (pq.size() > 1) {
        long long x = pq.top(); pq.pop();
        long long y = pq.top(); pq.pop();
        cost += x + y;
        pq.push(x + y);
    }
    return cost;
}
