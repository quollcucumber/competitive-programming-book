#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest number of intervals [l, r) that share a point. Needs l < r in each.
int maxOverlap(const vector<pair<long long, long long>>& intervals) {
    vector<pair<long long, int>> events;       // (position, change)
    for (auto [l, r] : intervals) {
        events.push_back({l, +1});
        events.push_back({r, -1});
    }
    sort(events.begin(), events.end());        // at equal positions -1 comes before +1
    int open = 0, best = 0;
    for (auto [position, change] : events) {
        open += change;
        best = max(best, open);
    }
    return best;
}
