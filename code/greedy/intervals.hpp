#pragma once
#include <bits/stdc++.h>
using namespace std;

// Half-open intervals [start, finish) with start < finish; touching ones do not overlap.
// Returns the positions of a largest set of pairwise disjoint intervals.
vector<int> mostDisjoint(const vector<pair<long long, long long>>& iv) {
    vector<int> order(iv.size()), chosen;
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(),
         [&](int x, int y) { return iv[x].second < iv[y].second; });
    long long lastFinish = LLONG_MIN;
    for (int i : order) {
        if (iv[i].first >= lastFinish) {  // starts after everything chosen has ended
            chosen.push_back(i);
            lastFinish = iv[i].second;
        }
    }
    return chosen;
}
