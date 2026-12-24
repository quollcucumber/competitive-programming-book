#pragma once
#include <bits/stdc++.h>
using namespace std;

// Union by size without path compression, so every union can be undone.
struct RollbackDSU {
    vector<int> parent, size;
    vector<int> history;  // the root that was attached, one entry per successful union
    int components;
    RollbackDSU(int n) : parent(n), size(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int v) const {
        while (parent[v] != v) v = parent[v];
        return v;
    }
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        components--;
        history.push_back(b);
        return true;
    }
    int snapshot() const { return history.size(); }
    void rollback(int snap) {
        while ((int)history.size() > snap) {
            int b = history.back();
            history.pop_back();
            size[parent[b]] -= size[b];
            parent[b] = b;
            components++;
        }
    }
};
