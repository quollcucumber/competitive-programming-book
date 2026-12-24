#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "euler-tour-flattening/subtree.hpp"

// Add to a path; read one vertex or the sum over a subtree.
struct PathAddSubtreeSum {
    const Tour& t;
    VertexAddSubtreeSum marks, weighted;  // sums of d[w] and of d[w] * (depth[w] + 1)
    PathAddSubtreeSum(const Tour& tour) : t(tour), marks(tour), weighted(tour) {}
    void mark(int v, long long x) {  // add x to every vertex from v up to the root
        marks.add(v, x);
        weighted.add(v, x * (t.depth[v] + 1));
    }
    void addPath(int u, int v, int l, long long x) {  // l must be the LCA of u and v
        mark(u, x), mark(v, x), mark(l, -x);
        if (t.parent[l] != -1) mark(t.parent[l], -x);
    }
    long long get(int v) const { return marks.subtreeSum(v); }
    long long subtreeSum(int v) const {
        return weighted.subtreeSum(v) - t.depth[v] * marks.subtreeSum(v);
    }
};
