#pragma once
#include <bits/stdc++.h>
using namespace std;

// Elements are 0..n-1.
struct DSU {
    vector<int> parent, size;  // size[r] is correct only while r is a root
    int components;

    explicit DSU(int n) : parent(n), size(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);  // parent[v] == v marks a root
    }
    int find(int v) {  // root of v's tree; every node on the way is hung under it
        if (parent[v] == v) return v;
        return parent[v] = find(parent[v]);
    }
    bool same(int a, int b) { return find(a) == find(b); }
    bool unite(int a, int b) {  // false if they were together already
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;  // small tree under large tree
        size[a] += size[b];
        components--;
        return true;
    }
};
