#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Link { long long w; int i, j; };

// Edges of a minimum spanning tree under Manhattan distance. O(n log n).
vector<Link> manhattanMST(vector<pair<long long, long long>> p) {
    int n = p.size();
    vector<int> id(n), up(n);
    iota(id.begin(), id.end(), 0), iota(up.begin(), up.end(), 0);
    vector<Link> cand, tree;
    for (int turn = 0; turn < 4; turn++) {
        sort(id.begin(), id.end(), [&](int i, int j) {
            auto [a, b] = p[i];
            auto [c, d] = p[j];
            return pair(a + b, a) < pair(c + d, c);
        });
        map<long long, int> open;               // -y -> point that still has no partner
        for (int i : id) {
            auto [x, y] = p[i];
            auto it = open.lower_bound(-y);     // partners below or level, highest first
            while (it != open.end()) {
                int j = it->second;
                long long dx = x - p[j].first, dy = y - p[j].second;
                if (dy > dx) break;
                cand.push_back({dx + dy, i, j});
                it = open.erase(it);
            }
            open[-y] = i;
        }
        for (auto& [x, y] : p) {                // bring the next sector into place
            if (turn % 2 == 0) swap(x, y);
            else x = -x;
        }
    }
    sort(cand.begin(), cand.end(), [](auto& a, auto& b) { return a.w < b.w; });
    auto root = [&](int v) {
        while (up[v] != v) v = up[v] = up[up[v]];
        return v;
    };
    for (auto& e : cand)
        if (root(e.i) != root(e.j)) up[root(e.i)] = root(e.j), tree.push_back(e);
    return tree;
}
