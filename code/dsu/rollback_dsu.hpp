#pragma once
#include <bits/stdc++.h>
using namespace std;

// DSU without path compression that can take back its latest unions.
struct RollbackDSU {
    vector<int> parent, size;
    vector<int> history;  // the root that was hung below another one, for each real union

    explicit RollbackDSU(int n) : parent(n), size(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int v) const {  // O(log n) thanks to union by size
        while (parent[v] != v) v = parent[v];
        return v;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        history.push_back(b);
        return true;
    }
    int snapshot() const { return history.size(); }
    void rollback(int snap) {  // return to the state at the time of snapshot()
        while ((int)history.size() > snap) {
            int b = history.back();
            history.pop_back();
            size[parent[b]] -= size[b];
            parent[b] = b;
        }
    }
};
