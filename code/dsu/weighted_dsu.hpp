#pragma once
#include <bits/stdc++.h>
using namespace std;

// Every element v has an unknown number x[v]. We are told differences x[b] - x[a].
struct WeightedDSU {
    vector<int> parent, size;
    vector<long long> up;  // up[v] = x[v] - x[parent[v]]; it is 0 for a root

    explicit WeightedDSU(int n) : parent(n), size(n, 1), up(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int v) {  // afterwards parent[v] is the root and up[v] = x[v] - x[root]
        if (parent[v] == v) return v;
        int p = parent[v], root = find(p);
        up[v] += up[p];  // (x[v] - x[p]) + (x[p] - x[root])
        return parent[v] = root;
    }
    bool same(int a, int b) { return find(a) == find(b); }
    long long diff(int a, int b) {  // x[b] - x[a]; needs same(a, b)
        find(a);
        find(b);
        return up[b] - up[a];
    }
    bool tell(int a, int b, long long d) {  // x[b] - x[a] = d; false = contradiction
        int ra = find(a), rb = find(b);
        if (ra == rb) return up[b] - up[a] == d;
        long long w = up[a] + d - up[b];  // x[rb] - x[ra]
        if (size[ra] < size[rb]) {
            swap(ra, rb);
            w = -w;
        }
        parent[rb] = ra;
        up[rb] = w;
        size[ra] += size[rb];
        return true;
    }
};
