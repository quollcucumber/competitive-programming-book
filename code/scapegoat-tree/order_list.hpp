#pragma once
#include <bits/stdc++.h>
using namespace std;

// A list where we insert after a given element and ask which of two elements is first.
// Handles are 0, 1, 2, ... in order of insertion; element 0 exists from the start.
struct OrderList {
    struct Node { int left, right, parent, nodes; unsigned long long lo, hi; };
    static constexpr int NIL = -1;
    vector<Node> a{{NIL, NIL, NIL, 1, 0, 1ULL << 63}};
    vector<int> order;
    int root = 0;

    unsigned long long label(int t) const { return (a[t].lo + a[t].hi) / 2; }
    bool before(int x, int y) const { return label(x) < label(y); }

    int count(int t) const { return t == NIL ? 0 : a[t].nodes; }
    void place(int t, int p, unsigned long long lo, unsigned long long hi) {
        a[t].parent = p;
        a[t].lo = lo;
        a[t].hi = hi;
    }
    void collect(int t) {
        if (t == NIL) return;
        collect(a[t].left);
        order.push_back(t);
        collect(a[t].right);
    }
    int build(int from, int to, int p, unsigned long long lo, unsigned long long hi) {
        if (from == to) return NIL;
        int mid = (from + to) / 2, t = order[mid];
        place(t, p, lo, hi);
        unsigned long long here = label(t);
        a[t].left = build(from, mid, t, lo, here);
        a[t].right = build(mid + 1, to, t, here, hi);
        a[t].nodes = to - from;
        return t;
    }
    int insertAfter(int x) {
        int id = a.size(), p = x;
        bool asRight = a[x].right == NIL;
        if (!asRight) {              // otherwise go to the leftmost node right of x
            p = a[x].right;
            while (a[p].left != NIL) p = a[p].left;
        }
        a.push_back({NIL, NIL, NIL, 1, 0, 0});
        if (asRight) { a[p].right = id; place(id, p, label(p), a[p].hi); }
        else { a[p].left = id; place(id, p, a[p].lo, label(p)); }

        int heavy = NIL;             // the highest node that is out of balance
        for (int t = p; t != NIL; t = a[t].parent) {
            a[t].nodes++;
            int bigger = max(count(a[t].left), count(a[t].right));
            if (10LL * bigger > 7LL * a[t].nodes) heavy = t;
        }
        if (heavy != NIL) {
            int up = a[heavy].parent;
            unsigned long long lo = a[heavy].lo, hi = a[heavy].hi;
            order.clear();
            collect(heavy);
            int top = build(0, order.size(), up, lo, hi);
            if (up == NIL) root = top;
            else (a[up].left == heavy ? a[up].left : a[up].right) = top;
        }
        return id;
    }
};
