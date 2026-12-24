#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many min-heaps in one pool. A heap is named by the id of its root; 0 = empty heap.
struct LeftistHeaps {
    struct Node { long long key; int left, right, dist; };
    vector<Node> t{{0, 0, 0, 0}};  // node 0 stands for "no node" and has dist 0

    int make(long long key) {  // a heap with one element
        t.push_back({key, 0, 0, 1});
        return (int)t.size() - 1;
    }
    int merge(int a, int b) {  // returns the root of the union; a and b are used up
        if (!a || !b) return a + b;
        if (t[b].key < t[a].key) swap(a, b);     // a has the smaller key and stays on top
        int r = merge(t[a].right, b);            // named first: t[a] is read again below
        t[a].right = r;
        if (t[t[a].left].dist < t[r].dist) swap(t[a].left, t[a].right);
        t[a].dist = t[t[a].right].dist + 1;
        return a;
    }
    long long top(int a) const { return t[a].key; }              // needs a != 0
    int pop(int a) { return merge(t[a].left, t[a].right); }      // needs a != 0
    int push(int a, long long key) { return merge(a, make(key)); }
};
