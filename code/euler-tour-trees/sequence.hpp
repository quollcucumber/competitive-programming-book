#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many sequences in one pool. Nodes are 1..; 0 is the empty sequence. A treap with parent
// pointers. A node is "real" if it counts for sums and additions (weight 1, not 0).
struct SequencePool {
    struct Node {
        int left = 0, right = 0, up = 0;
        unsigned priority = 0;
        int real = 0, reals = 0;           // own flag, number of real nodes in the subtree
        long long value = 0, sum = 0;
        long long add = 0;                 // still to be added to both child subtrees
    };
    vector<Node> t;
    mt19937 rng{712367};

    SequencePool() : t(1) {}
    int newNode(long long value, bool real) {
        Node x;
        x.priority = rng(); x.real = x.reals = real; x.value = x.sum = value;
        t.push_back(x);
        return t.size() - 1;
    }
    void apply(int x, long long a) {
        t[x].value += a * t[x].real; t[x].sum += a * t[x].reals; t[x].add += a;
    }
    void push(int x) {
        if (t[x].add) {
            if (t[x].left) apply(t[x].left, t[x].add);
            if (t[x].right) apply(t[x].right, t[x].add);
            t[x].add = 0;
        }
    }
    void pull(int x) {
        const Node &l = t[t[x].left], &r = t[t[x].right];
        t[x].sum = l.sum + t[x].value + r.sum;
        t[x].reals = l.reals + t[x].real + r.reals;
    }
    void setLeft(int x, int c) { t[x].left = c; if (c) t[c].up = x; }
    void setRight(int x, int c) { t[x].right = c; if (c) t[c].up = x; }

    int root(int x) const { while (t[x].up) x = t[x].up; return x; }

    int merge(int a, int b) {              // a and b are roots, a comes first
        if (!a || !b) return a | b;
        if (t[a].priority > t[b].priority) {
            push(a); setRight(a, merge(t[a].right, b)); pull(a);
            return a;
        }
        push(b); setLeft(b, merge(a, t[b].left)); pull(b);
        return b;
    }
    // Cuts the sequence containing x into two, next to x. x goes to the first part if
    // xFirst, otherwise to the second. Returns the roots of both parts.
    pair<int, int> split(int x, bool xFirst) {
        vector<int> path;
        for (int y = x; y; y = t[y].up) path.push_back(y);
        for (int i = path.size() - 1; i >= 0; i--) push(path[i]);
        int a = xFirst ? x : t[x].left, b = xFirst ? t[x].right : x;
        if (xFirst) t[x].right = 0; else t[x].left = 0;
        pull(x);
        for (int i = 1; i < (int)path.size(); i++) {
            int p = path[i];
            if (t[p].left == path[i - 1]) setLeft(p, b), b = p;    // p comes after the cut
            else setRight(p, a), a = p;                            // p comes before it
            pull(p);
        }
        t[a].up = t[b].up = 0;
        return {a, b};
    }
};
