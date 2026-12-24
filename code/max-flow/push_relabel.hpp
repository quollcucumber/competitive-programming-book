#pragma once
#include <bits/stdc++.h>
using namespace std;

struct PushRelabel {                          // FIFO rule with the gap heuristic
    struct Edge { int to; long long cap; };
    int n;
    vector<Edge> edges;
    vector<vector<int>> out;
    PushRelabel(int n) : n(n), out(n) {}
    void addEdge(int u, int v, long long cap) {
        out[u].push_back(edges.size()); edges.push_back({v, cap});
        out[v].push_back(edges.size()); edges.push_back({u, 0});
    }
    long long maxFlow(int s, int t) {         // needs s != t
        vector<long long> excess(n, 0);
        vector<int> height(n, 0), nextEdge(n, 0), atHeight(2 * n + 1, 0);
        queue<int> active;                    // vertices other than s, t with excess
        height[s] = n;
        atHeight[0] = n - 1;
        atHeight[n] = 1;
        auto push = [&](int v, int id, long long amount) {
            int to = edges[id].to;
            if (amount == 0) return;
            if (excess[to] == 0 && to != s && to != t) active.push(to);
            edges[id].cap -= amount;  edges[id ^ 1].cap += amount;
            excess[v] -= amount;      excess[to] += amount;
        };
        auto setHeight = [&](int v, int h) {
            atHeight[height[v]]--;
            atHeight[height[v] = h]++;
            nextEdge[v] = 0;
        };
        for (int id : out[s]) push(s, id, edges[id].cap);
        while (!active.empty()) {
            int v = active.front();
            active.pop();
            for (int& i = nextEdge[v]; i < (int)out[v].size() && excess[v] > 0; ) {
                auto [to, cap] = edges[out[v][i]];
                if (cap > 0 && height[v] == height[to] + 1)
                    push(v, out[v][i], min(excess[v], cap));
                if (excess[v] > 0) i++;
            }
            if (excess[v] == 0) continue;
            int old = height[v], lowest = 2 * n;
            for (int id : out[v])
                if (edges[id].cap > 0) lowest = min(lowest, height[edges[id].to]);
            setHeight(v, lowest + 1);         // relabel
            if (atHeight[old] == 0 && old < n)        // gap: nothing above it reaches t
                for (int u = 0; u < n; u++)
                    if (height[u] > old && height[u] < n) setHeight(u, n + 1);
            active.push(v);
        }
        return excess[t];
    }
};
