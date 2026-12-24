#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices are 0..n-1. The total flow must fit in a long long.
struct Dinic {
    struct Edge { int to; long long cap; };   // cap = residual capacity
    vector<Edge> edges;                       // edge id and its reverse are id and id^1
    vector<vector<int>> out;
    vector<int> level, nextEdge;
    Dinic(int n) : out(n), level(n), nextEdge(n) {}

    // For an undirected edge pass backCap = cap. Returns the id of the edge.
    int addEdge(int u, int v, long long cap, long long backCap = 0) {
        int id = edges.size();
        edges.push_back({v, cap});     out[u].push_back(id);
        edges.push_back({u, backCap}); out[v].push_back(id + 1);
        return id;
    }
    long long flowOn(int id) const { return edges[id ^ 1].cap; }  // if backCap was 0

    bool buildLevels(int s, int t) {
        fill(level.begin(), level.end(), -1);
        vector<int> queue = {s};
        level[s] = 0;
        for (size_t i = 0; i < queue.size(); i++) {
            int v = queue[i];
            for (int id : out[v]) {
                auto [to, cap] = edges[id];
                if (cap > 0 && level[to] == -1) {
                    level[to] = level[v] + 1;
                    queue.push_back(to);
                }
            }
        }
        return level[t] != -1;
    }
    // Sends up to limit units from v to t down the levels; returns the amount sent.
    long long send(int v, int t, long long limit) {
        if (v == t) return limit;
        long long sent = 0;
        for (int& i = nextEdge[v]; i < (int)out[v].size(); i++) {  // i is a reference
            int id = out[v][i];
            auto [to, cap] = edges[id];
            if (cap == 0 || level[to] != level[v] + 1) continue;
            long long d = send(to, t, min(limit - sent, cap));
            edges[id].cap -= d;
            edges[id ^ 1].cap += d;
            sent += d;
            if (sent == limit) return sent;   // do not advance i: this edge may have room
        }
        return sent;
    }
    long long maxFlow(int s, int t) {         // needs s != t
        long long total = 0;
        while (buildLevels(s, t)) {
            fill(nextEdge.begin(), nextEdge.end(), 0);
            total += send(s, t, LLONG_MAX);
        }
        return total;
    }
    // After maxFlow: true for the vertices on the source side of a minimum cut.
    bool onSourceSide(int v) const { return level[v] != -1; }
};
