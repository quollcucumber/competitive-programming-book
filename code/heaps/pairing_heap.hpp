#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many min-heaps in one pool. A heap is named by the id of its root; 0 = empty heap.
struct PairingHeaps {
    struct Node { long long key; int child, sibling; };
    vector<Node> t{{0, 0, 0}};

    int make(long long key) {
        t.push_back({key, 0, 0});
        return (int)t.size() - 1;
    }
    int merge(int a, int b) {  // O(1): the larger root becomes a child of the smaller
        if (!a || !b) return a + b;
        if (t[b].key < t[a].key) swap(a, b);
        t[b].sibling = t[a].child;
        t[a].child = b;
        return a;
    }
    long long top(int a) const { return t[a].key; }  // needs a != 0
    int pop(int a) {                                 // needs a != 0
        vector<int> pairs;
        for (int c = t[a].child; c;) {  // first pass: merge the children two by two
            int d = t[c].sibling, rest = d ? t[d].sibling : 0;
            t[c].sibling = 0;
            if (d) t[d].sibling = 0;
            pairs.push_back(merge(c, d));
            c = rest;
        }
        int root = 0;                   // second pass: from the last pair to the first
        for (int i = (int)pairs.size() - 1; i >= 0; i--) root = merge(pairs[i], root);
        return root;
    }
};
