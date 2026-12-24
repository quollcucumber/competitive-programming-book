#pragma once
#include <bits/stdc++.h>
using namespace std;

// Vertices 0..n-1. The starting graph must have no cycle of negative total cost
// among its edges with cap > 0. Single edges with negative cost are fine.
struct MinCostFlow {
    struct Edge { int to; long long cap, cost; };
    static constexpr long long INF = LLONG_MAX / 4;
    vector<Edge> edges;                       // the reverse of edge id is id^1
    vector<vector<int>> out;
    MinCostFlow(int n) : out(n) {}

    int addEdge(int u, int v, long long cap, long long cost) {
        int id = edges.size();
        edges.push_back({v, cap, cost}); out[u].push_back(id);
        edges.push_back({u, 0, -cost});  out[v].push_back(id + 1);
        return id;
    }
    long long flowOn(int id) const { return edges[id ^ 1].cap; }

    // Sends up to maxFlow units from s to t as cheaply as possible: returns {flow, cost}.
    // With stopEarly it stops once another unit would not lower the total cost.
    pair<long long, long long> solve(int s, int t, long long maxFlow = INF,
                                     bool stopEarly = false) {
        int n = out.size();
        vector<long long> pot(n, INF), dist(n);
        vector<int> via(n);                   // via[v] = last edge on the path to v
        pot[s] = 0;
        for (bool changed = true; changed; ) {                // Bellman-Ford
            changed = false;
            for (int v = 0; v < n; v++) if (pot[v] < INF)
                for (int id : out[v]) {
                    auto [to, cap, cost] = edges[id];
                    if (cap > 0 && pot[v] + cost < pot[to]) {
                        pot[to] = pot[v] + cost;
                        changed = true;
                    }
                }
        }
        long long flow = 0, total = 0;
        while (flow < maxFlow) {
            fill(dist.begin(), dist.end(), INF);
            priority_queue<pair<long long, int>, vector<pair<long long, int>>,
                           greater<>> heap;
            heap.push({dist[s] = 0, s});
            while (!heap.empty()) {                           // Dijkstra
                auto [d, v] = heap.top();
                heap.pop();
                if (d > dist[v]) continue;
                for (int id : out[v]) {
                    auto [to, cap, cost] = edges[id];
                    if (cap == 0) continue;
                    long long nd = d + cost + pot[v] - pot[to];   // reduced cost >= 0
                    if (nd < dist[to]) {
                        dist[to] = nd;
                        via[to] = id;
                        heap.push({nd, to});
                    }
                }
            }
            if (dist[t] == INF) break;
            for (int v = 0; v < n; v++) if (dist[v] < INF) pot[v] += dist[v];
            long long price = pot[t] - pot[s];                // true cost of the path
            if (stopEarly && price >= 0) break;
            long long amount = maxFlow - flow;
            for (int v = t; v != s; v = edges[via[v] ^ 1].to)
                amount = min(amount, edges[via[v]].cap);
            for (int v = t; v != s; v = edges[via[v] ^ 1].to) {
                edges[via[v]].cap -= amount;
                edges[via[v] ^ 1].cap += amount;
            }
            flow += amount;
            total += amount * price;
        }
        return {flow, total};
    }
};
