#pragma once
#include <bits/stdc++.h>
using namespace std;

// Dinic's maximum flow on an undirected graph, reusable for many (s, t) pairs.
struct UndirectedFlow {
    struct Arc { int to; long long cap, original; };
    vector<Arc> arcs;            // arcs 2i and 2i+1 are the two directions of edge i
    vector<vector<int>> out;
    vector<int> level, next;
    UndirectedFlow(int n) : out(n) {}
    void addEdge(int u, int v, long long w) {
        out[u].push_back(arcs.size()); arcs.push_back({v, w, w});
        out[v].push_back(arcs.size()); arcs.push_back({u, w, w});
    }
    bool bfs(int s, int t) {
        level.assign(out.size(), -1);
        level[s] = 0;
        vector<int> q = {s};
        for (size_t i = 0; i < q.size(); i++)
            for (int e : out[q[i]]) if (arcs[e].cap > 0 && level[arcs[e].to] < 0) {
                level[arcs[e].to] = level[q[i]] + 1;
                q.push_back(arcs[e].to);
            }
        return level[t] >= 0;
    }
    long long push(int v, int t, long long limit) {
        if (v == t) return limit;
        long long sent = 0;
        for (int& i = next[v]; i < (int)out[v].size(); i++) {
            int e = out[v][i];
            if (arcs[e].cap == 0 || level[arcs[e].to] != level[v] + 1) continue;
            long long f = push(arcs[e].to, t, min(limit - sent, arcs[e].cap));
            arcs[e].cap -= f;
            arcs[e ^ 1].cap += f;
            sent += f;
            if (sent == limit) break;
        }
        return sent;
    }
    // Afterwards level[v] >= 0 exactly for the vertices on s's side of a minimum cut.
    long long maxFlow(int s, int t) {
        for (auto& a : arcs) a.cap = a.original;
        long long flow = 0;
        while (bfs(s, t)) {
            next.assign(out.size(), 0);
            flow += push(s, t, LLONG_MAX);
        }
        return flow;
    }
};
