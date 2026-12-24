#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[k] = largest total weight of a common independent set with exactly k elements.
// The vector stops at the largest possible k. Weights may be negative.
template <class M1, class M2>
vector<long long> weightedIntersection(const vector<long long>& w, M1& m1, M2& m2) {
    int size = w.size();
    vector<char> in(size, 0);
    vector<long long> result{0};
    while (true) {
        vector<int> I;
        for (int x = 0; x < size; x++) if (in[x]) I.push_back(x);
        using Cost = pair<long long, int>;           // (minus the gain, number of vertices)
        const Cost INF{LLONG_MAX / 4, 0};
        vector<Cost> dist(size, INF);
        vector<int> from(size, -1);
        vector<char> sink(size, 0);
        vector<pair<int, int>> arcs;
        auto cost = [&](int x) { return in[x] ? w[x] : -w[x]; };

        m1.clear(); m2.clear();
        for (int y : I) m1.add(y), m2.add(y);
        for (int x = 0; x < size; x++) if (!in[x]) {
            if (m1.canAdd(x)) dist[x] = {cost(x), 1};
            sink[x] = m2.canAdd(x);
        }
        for (int y : I) {
            m1.clear(); m2.clear();
            for (int z : I) if (z != y) m1.add(z), m2.add(z);
            for (int x = 0; x < size; x++) if (!in[x]) {
                if (m1.canAdd(x)) arcs.push_back({y, x});
                if (m2.canAdd(x)) arcs.push_back({x, y});
            }
        }
        for (bool changed = true; changed;) {        // Bellman-Ford
            changed = false;
            for (auto [u, v] : arcs) if (dist[u] != INF) {
                Cost c{dist[u].first + cost(v), dist[u].second + 1};
                if (c < dist[v]) dist[v] = c, from[v] = u, changed = true;
            }
        }
        int end = -1;
        for (int x = 0; x < size; x++)
            if (sink[x] && dist[x] != INF && (end == -1 || dist[x] < dist[end])) end = x;
        if (end == -1) return result;
        result.push_back(result.back() - dist[end].first);
        for (int u = end; u != -1; u = from[u]) in[u] ^= 1;
    }
}
