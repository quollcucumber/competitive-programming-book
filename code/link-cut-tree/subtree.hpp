#pragma once
#include <bits/stdc++.h>
using namespace std;

// Forest on 1..n with numbers on the vertices. Sums over subtrees and whole trees.
struct SubtreeLinkCut {
    struct Node {
        int child[2] = {0, 0}, up = 0;
        bool flip = false;
        long long value = 0;
        long long side = 0;                // sum of all over the path children
        long long all = 0;                 // value + side + all of both splay children
    };
    vector<Node> t;

    SubtreeLinkCut(int n) : t(n + 1) {}
    bool isRoot(int x) { return t[t[x].up].child[0] != x && t[t[x].up].child[1] != x; }
    void pull(int x) {
        auto [l, r] = t[x].child;
        t[x].all = t[x].value + t[x].side + t[l].all + t[r].all;
    }
    void reverse(int x) {
        if (x) swap(t[x].child[0], t[x].child[1]), t[x].flip = !t[x].flip;
    }
    void push(int x) {
        if (t[x].flip) reverse(t[x].child[0]), reverse(t[x].child[1]), t[x].flip = false;
    }
    void rotate(int x) {
        int p = t[x].up, g = t[p].up, side = t[p].child[1] == x, mid = t[x].child[!side];
        if (!isRoot(p)) t[g].child[t[g].child[1] == p] = x;
        t[p].child[side] = mid; if (mid) t[mid].up = p;
        t[x].child[!side] = p;  t[p].up = x;
        t[x].up = g;
        pull(p); pull(x);
    }
    void splay(int x) {
        push(x);
        while (!isRoot(x)) {
            int p = t[x].up, g = t[p].up;
            bool single = isRoot(p);
            if (!single) push(g);
            push(p); push(x);
            if (!single) rotate((t[g].child[1] == p) == (t[p].child[1] == x) ? p : x);
            rotate(x);
        }
    }
    void access(int v) {
        for (int y = v, last = 0; y; last = y, y = t[y].up) {
            splay(y);
            t[y].side += t[t[y].child[1]].all;    // the old child becomes a path child
            t[y].side -= t[last].all;             // the new one stops being one
            t[y].child[1] = last;
            pull(y);
        }
        splay(v);
    }
    void makeRoot(int v) { access(v); reverse(v); }
    void link(int u, int v) {              // u and v must be in different trees
        makeRoot(u); access(v);
        t[u].up = v;
        t[v].side += t[u].all;
        pull(v);
    }
    void cut(int u, int v) {               // the edge u-v must exist
        makeRoot(u); access(v);
        t[v].child[0] = t[u].up = 0;
        pull(v);
    }
    void add(int v, long long x) { access(v); t[v].value += x; pull(v); }
    long long tree(int v) { access(v); return t[v].all; }
    long long subtree(int v, int root) {   // of v, when the tree is rooted at root
        makeRoot(root); access(v);
        return t[v].value + t[v].side;
    }
};
