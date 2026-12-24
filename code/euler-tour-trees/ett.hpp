#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "euler-tour-trees/sequence.hpp"

// Forest on vertices 1..n with numbers on the vertices, all 0 at first.
struct EulerTourForest {
    SequencePool s;                        // node v is the vertex v, later nodes are arcs
    map<pair<int, int>, int> arc;          // arc[{u, v}]: the node for walking u -> v

    EulerTourForest(int n) {
        for (int v = 1; v <= n; v++) s.newNode(0, true);
    }

    bool connected(int u, int v) const { return s.root(u) == s.root(v); }
    int reroot(int v) {                    // the tour now starts at v; returns its root
        auto [before, from] = s.split(v, false);
        return s.merge(from, before);
    }
    bool link(int u, int v) {              // false if already connected
        if (connected(u, v)) return false;
        int there = arc[{u, v}] = s.newNode(0, false);
        int back = arc[{v, u}] = s.newNode(0, false);
        int a = s.merge(reroot(u), there), b = s.merge(reroot(v), back);
        s.merge(a, b);
        return true;
    }
    // Cuts the tour into before + inside + after. The inside starts with the arc u -> v,
    // ends with v -> u, and between them is the side of v. The edge u-v must exist.
    array<int, 3> isolate(int u, int v) {
        reroot(u);                         // so that u -> v comes before v -> u
        auto [before, rest] = s.split(arc[{u, v}], false);
        auto [inside, after] = s.split(arc[{v, u}], true);
        return {before, inside, after};
    }
    bool cut(int u, int v) {               // false if there is no such edge
        if (!arc.count({u, v})) return false;
        auto [before, inside, after] = isolate(u, v);
        s.merge(before, after);
        s.split(arc[{u, v}], true);        // take both arcs off the inside
        s.split(arc[{v, u}], false);
        arc.erase({u, v}); arc.erase({v, u});
        return true;
    }
    void add(int v, long long x) {         // to one vertex
        s.t[v].value += x;
        for (int y = v; y; y = s.t[y].up) s.t[y].sum += x;
    }
    long long treeSum(int v) const { return s.t[s.root(v)].sum; }
    void treeAdd(int v, long long x) { s.apply(s.root(v), x); }

    // The part containing v after removing the edge v-parent, without removing it.
    long long subtreeSum(int v, int parent) {
        auto [a, b, c] = isolate(parent, v);
        long long result = s.t[b].sum;
        s.merge(s.merge(a, b), c);
        return result;
    }
    void subtreeAdd(int v, int parent, long long x) {
        auto [a, b, c] = isolate(parent, v);
        s.apply(b, x);
        s.merge(s.merge(a, b), c);
    }
};
