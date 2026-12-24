#pragma once
#include <bits/stdc++.h>
using namespace std;

// Forest on vertices 1..n. Op combines values and must be associative; unit is its neutral
// element. Path results are combined in path order, so Op need not be commutative.
template <class T, class Op> struct LinkCut {
    struct Node {
        int child[2] = {0, 0};             // smaller depth, larger depth
        int up = 0;                        // splay parent, or path parent at a splay root
        bool flip = false;                 // the children still have to be reversed
        T value, down, back;               // down: top to bottom, back: bottom to top
    };
    vector<Node> t;                        // t[0] is the empty tree
    Op op;

    LinkCut(int n, T unit) : t(n + 1) {
        for (auto& x : t) x.value = x.down = x.back = unit;
    }
    bool isRoot(int x) { return t[t[x].up].child[0] != x && t[t[x].up].child[1] != x; }
    void pull(int x) {
        Node &a = t[t[x].child[0]], &b = t[t[x].child[1]];
        t[x].down = op(op(a.down, t[x].value), b.down);
        t[x].back = op(op(b.back, t[x].value), a.back);
    }
    void reverse(int x) {
        if (!x) return;
        swap(t[x].child[0], t[x].child[1]);
        swap(t[x].down, t[x].back);
        t[x].flip = !t[x].flip;
    }
    void push(int x) {
        if (!t[x].flip) return;
        reverse(t[x].child[0]); reverse(t[x].child[1]);
        t[x].flip = false;
    }
    void rotate(int x) {                   // x moves above its splay parent p
        int p = t[x].up, g = t[p].up, side = t[p].child[1] == x, mid = t[x].child[!side];
        if (!isRoot(p)) t[g].child[t[g].child[1] == p] = x;
        t[p].child[side] = mid; if (mid) t[mid].up = p;
        t[x].child[!side] = p;  t[p].up = x;
        t[x].up = g;                       // also hands over the path parent
        pull(p); pull(x);
    }
    void splay(int x) {
        push(x);
        while (!isRoot(x)) {
            int p = t[x].up, g = t[p].up;
            bool single = isRoot(p);
            if (!single) push(g);
            push(p); push(x);
            if (!single) {
                bool line = (t[g].child[1] == p) == (t[p].child[1] == x);
                rotate(line ? p : x);
            }
            rotate(x);
        }
    }
    // Makes root..v a preferred path that ends at v, with v at the top of its splay tree.
    // Returns the last vertex at which the walk joined another path.
    int access(int v) {
        int last = 0;
        for (int y = v; y; y = t[y].up) {
            splay(y);
            t[y].child[1] = last;
            pull(y);
            last = y;
        }
        splay(v);
        return last;
    }
    void makeRoot(int v) { access(v); reverse(v); }
    int findRoot(int v) {
        access(v);
        while (push(v), t[v].child[0]) v = t[v].child[0];
        splay(v);
        return v;
    }
    bool connected(int u, int v) { return findRoot(u) == findRoot(v); }
    bool link(int u, int v) {              // false if already connected
        makeRoot(u);
        if (findRoot(v) == u) return false;
        splay(v);
        t[u].up = v;
        return true;
    }
    bool cut(int u, int v) {               // false if there is no edge u-v
        makeRoot(u); access(v);
        if (t[v].child[0] != u || t[u].child[0] || t[u].child[1]) return false;
        t[v].child[0] = t[u].up = 0;
        pull(v);
        return true;
    }
    void set(int v, T x) { splay(v); t[v].value = x; pull(v); }
    T path(int u, int v) {                 // from u to v, must be connected
        makeRoot(u); access(v);
        return t[v].down;
    }
    int lca(int u, int v, int root) {      // all three in one tree
        makeRoot(root); access(u);
        return access(v);
    }
};
