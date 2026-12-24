#pragma once
#include <bits/stdc++.h>
using namespace std;

// Split {0, ..., n-1} into groups, where the group T costs cost[T] (T a nonempty mask).
// cost has size 2^n. Returns the smallest total and the groups. Time O(3^n).
pair<long long, vector<int>> cheapestPartition(const vector<long long>& cost) {
    int full = cost.size() - 1;
    vector<long long> best(full + 1, LLONG_MAX);
    vector<int> group(full + 1, 0);
    best[0] = 0;
    for (int S = 1; S <= full; S++) {
        int low = S & -S, rest = S ^ low;
        // T runs over the subsets of rest; low always joins the group
        for (int T = rest;; T = (T - 1) & rest) {
            long long c = cost[T | low] + best[rest ^ T];
            if (c < best[S]) best[S] = c, group[S] = T | low;
            if (T == 0) break;
        }
    }
    vector<int> groups;
    for (int S = full; S; S ^= group[S]) groups.push_back(group[S]);
    return {best[full], groups};
}
