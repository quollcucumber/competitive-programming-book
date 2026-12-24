#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "segment-tree/segtree.hpp"

// Largest r such that ok(a[l] op ... op a[r - 1]) is true, where l <= r <= n.
// ok(M::e()) must be true, and once ok fails it must keep failing as r grows.
template <class M, class Pred>
int maxRight(const SegTree<M>& tree, int l, Pred ok) {
    if (l == tree.n) return l;
    auto acc = M::e();     // combination of everything accepted so far
    int v = tree.size + l;
    while (true) {
        while (v % 2 == 0) v /= 2;       // largest node that starts at this position
        auto next = M::op(acc, tree.t[v]);
        if (!ok(next)) break;            // the end lies inside node v
        acc = next;
        v++;                             // the node just to the right
        if ((v & -v) == v) return tree.n;  // v was the last node of its level
    }
    while (v < tree.size) {
        v *= 2;
        auto next = M::op(acc, tree.t[v]);
        if (ok(next)) { acc = next; v++; }
    }
    return min(v - tree.size, tree.n);
}
