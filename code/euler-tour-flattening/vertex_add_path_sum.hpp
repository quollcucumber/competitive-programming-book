#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "euler-tour-flattening/subtree.hpp"

// Change one vertex, sum over a path.
struct VertexAddPathSum {
    const Tour& t;
    SubtreeAddVertexGet toRoot;  // toRoot.get(v) = sum of values from the root down to v
    VertexAddPathSum(const Tour& tour) : t(tour), toRoot(tour) {}
    void add(int v, long long x) { toRoot.addSubtree(v, x); }
    long long pathSum(int u, int v, int l) const {  // l must be the LCA of u and v
        long long s = toRoot.get(u) + toRoot.get(v) - toRoot.get(l);
        return t.parent[l] == -1 ? s : s - toRoot.get(t.parent[l]);
    }
};
