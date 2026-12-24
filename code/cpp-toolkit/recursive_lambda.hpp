#pragma once
#include <bits/stdc++.h>
using namespace std;

// parent[v] is the boss of person v, and parent[0] == -1. Every other person has
// person 0 above them after some number of steps. Returns the size of each team:
// the person plus everybody below. O(n).
vector<int> teamSizes(const vector<int>& parent) {
    int n = parent.size();
    vector<vector<int>> below(n);
    for (int v = 1; v < n; v++) below[parent[v]].push_back(v);
    vector<int> teamSize(n, 1);
    auto visit = [&](auto&& self, int v) -> void {
        for (int child : below[v]) {
            self(self, child);
            teamSize[v] += teamSize[child];
        }
    };
    visit(visit, 0);
    return teamSize;
}
