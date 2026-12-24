#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "euler-tour-flattening/subtree.hpp"

// Add to a whole subtree; sum over a path.
struct SubtreeAddPathSum {
    const Tour& t;
    SubtreeAddVertexGet slope, constant;  // root sum of w = slope * depth[w] + constant
    SubtreeAddPathSum(const Tour& tour) : t(tour), slope(tour), constant(tour) {}
    void addSubtree(int v, long long x) {
        slope.addSubtree(v, x);
        constant.addSubtree(v, x * (1 - t.depth[v]));
    }
    long long rootSum(int w) const { return slope.get(w) * t.depth[w] + constant.get(w); }
    long long pathSum(int u, int v, int l) const {  // l must be the LCA of u and v
        long long s = rootSum(u) + rootSum(v) - rootSum(l);
        return t.parent[l] == -1 ? s : s - rootSum(t.parent[l]);
    }
};
