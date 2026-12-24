#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[v] = number of unordered pairs of different vertices whose LCA is v (root 0)
// and whose values add up to target.
struct PairsAtLca {
    const vector<vector<int>>& adj;
    const vector<long long>& value;
    long long target;
    vector<long long> result;
    PairsAtLca(const vector<vector<int>>& g, const vector<long long>& a, long long t)
        : adj(g), value(a), target(t), result(g.size()) { solve(0, -1); }
    map<long long, int> solve(int v, int parent) {
        map<long long, int> mine{{value[v], 1}};  // value -> how many vertices have it
        for (int c : adj[v]) if (c != parent) {
            map<long long, int> other = solve(c, v);
            if (other.size() > mine.size()) swap(mine, other);
            for (auto [x, cnt] : other) {         // first count across the two parts
                auto it = mine.find(target - x);
                if (it != mine.end()) result[v] += (long long)cnt * it->second;
            }
            for (auto [x, cnt] : other) mine[x] += cnt;  // then merge
        }
        return mine;
    }
};
