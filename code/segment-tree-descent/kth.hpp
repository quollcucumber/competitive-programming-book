#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "segment-tree/segtree.hpp"

struct Count {
    using T = int;
    static T e() { return 0; }
    static T op(T a, T b) { return a + b; }
};

// tree holds counts (all >= 0). Position of the k-th item, k = 1, 2, ...,
// or -1 if there are fewer than k items.
int kthItem(const SegTree<Count>& tree, int k) {
    if (tree.t[1] < k) return -1;
    int v = 1;
    while (v < tree.size) {
        v = 2 * v;                    // try the left child
        if (tree.t[v] < k) {
            k -= tree.t[v];           // skip all of it
            v++;                      // and move to the right child
        }
    }
    return v - tree.size;
}
