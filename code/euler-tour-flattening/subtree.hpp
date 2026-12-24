#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "euler-tour-flattening/tour.hpp"
#include "euler-tour-flattening/fenwick.hpp"

// Change one vertex, sum over a subtree.
struct VertexAddSubtreeSum {
    const Tour& t;
    Fenwick f;
    VertexAddSubtreeSum(const Tour& tour) : t(tour), f(tour.in.size()) {}
    void add(int v, long long x) { f.add(t.in[v], x); }
    long long subtreeSum(int v) const { return f.before(t.out[v]) - f.before(t.in[v]); }
};

// Add to a whole subtree, read one vertex. The Fenwick tree holds differences.
struct SubtreeAddVertexGet {
    const Tour& t;
    Fenwick f;
    SubtreeAddVertexGet(const Tour& tour) : t(tour), f(tour.in.size()) {}
    void addSubtree(int v, long long x) { f.add(t.in[v], x), f.add(t.out[v], -x); }
    long long get(int v) const { return f.before(t.in[v] + 1); }
};
