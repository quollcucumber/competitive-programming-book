#pragma once
#include <bits/stdc++.h>
using namespace std;

struct TimedEdge { int l, r, u, v; };  // exists at times l, ..., r-1

// For each time 0..T-1: is the graph bipartite? Divide and conquer without a stored tree.
struct OfflineBipartite {
    vector<int> parent, size, side;  // side[v]: colour of v relative to parent[v]
    vector<char> answer;
    OfflineBipartite(int n, int T, const vector<TimedEdge>& edges)
        : parent(n), size(n, 1), side(n, 0), answer(T, 0) {
        iota(parent.begin(), parent.end(), 0);
        if (T > 0) solve(0, T, edges);
    }
private:
    pair<int, int> find(int v) {     // root, and colour of v relative to the root
        int c = 0;
        while (parent[v] != v) c ^= side[v], v = parent[v];
        return {v, c};
    }
    void solve(int lo, int hi, const vector<TimedEdge>& edges) {
        int mid = (lo + hi) / 2;
        vector<TimedEdge> left, right;
        vector<int> attached;
        bool ok = true;
        for (auto& e : edges) {
            if (e.l <= lo && hi <= e.r) {
                auto [a, ca] = find(e.u);
                auto [b, cb] = find(e.v);
                if (a == b) {
                    if (ca == cb) { ok = false; break; }  // odd cycle for all of [lo, hi)
                    continue;
                }
                if (size[a] < size[b]) swap(a, b);
                parent[b] = a;
                size[a] += size[b];
                side[b] = ca ^ cb ^ 1;       // makes the ends of e differ
                attached.push_back(b);
            } else {
                if (e.l < mid && lo < e.r) left.push_back(e);
                if (e.r > mid && e.l < hi) right.push_back(e);
            }
        }
        if (ok && hi - lo == 1) answer[lo] = 1;
        else if (ok) solve(lo, mid, left), solve(mid, hi, right);
        while (!attached.empty()) {
            int b = attached.back();
            attached.pop_back();
            size[parent[b]] -= size[b];
            parent[b] = b;
            side[b] = 0;
        }
    }
};
