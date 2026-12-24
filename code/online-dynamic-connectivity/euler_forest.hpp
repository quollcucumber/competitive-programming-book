#pragma once
#include <bits/stdc++.h>
using namespace std;

// Euler tours in splay trees. One pool of nodes holds the tours of every level.
// A tour contains one node per vertex and two arc nodes per tree edge.
struct EulerForest {
    enum { TREE = 1, EXTRA = 2 };       // marks: see the text
    struct Node {
        int ch[2] = {0, 0}, p = 0, vertices = 0, id;
        char own = 0, any = 0;          // own marks, and marks present in the subtree
        bool isVertex;
    };
    vector<Node> t = vector<Node>(1);   // node 0 is the empty tree

    int newNode(int id, bool isVertex) {
        Node x;
        x.id = id;
        x.isVertex = isVertex;
        x.vertices = isVertex;
        t.push_back(x);
        return t.size() - 1;
    }
    void pull(int x) {
        auto& [l, r] = t[x].ch;
        t[x].vertices = t[l].vertices + t[x].isVertex + t[r].vertices;
        t[x].any = t[l].any | t[x].own | t[r].any;
    }
    void rotate(int x) {
        int p = t[x].p, g = t[p].p, d = t[p].ch[1] == x, c = t[x].ch[!d];
        if (g) t[g].ch[t[g].ch[1] == p] = x;
        t[x].p = g, t[p].p = x;
        t[x].ch[!d] = p, t[p].ch[d] = c;
        if (c) t[c].p = p;
        pull(p), pull(x);
    }
    int splay(int x) {
        while (int p = t[x].p) {
            if (int g = t[p].p) rotate((t[g].ch[1] == p) == (t[p].ch[1] == x) ? p : x);
            rotate(x);
        }
        return x;
    }
    int join(int a, int b) {            // concatenate two tours given by their roots
        if (!a || !b) return a + b;
        while (t[a].ch[1]) a = t[a].ch[1];
        splay(a);
        t[a].ch[1] = b, t[b].p = a;
        pull(a);
        return a;
    }
    int detachChild(int x, int d) {     // x is a root; cut off one side of it
        int c = t[x].ch[d];
        t[x].ch[d] = t[c].p = 0;
        pull(x);
        return c;
    }
    int startAt(int x) {                // rotate the cyclic tour so that x comes first
        splay(x);
        int before = detachChild(x, 0);
        return join(x, before);
    }
    bool connected(int x, int y) {
        if (x == y) return true;
        splay(x), splay(y);
        return t[x].p != 0;
    }
    int sizeOf(int x) { return t[splay(x)].vertices; }
    void mark(int x, int bit, bool on) {
        splay(x);
        t[x].own = on ? t[x].own | bit : t[x].own & ~bit;
        pull(x);
    }
    int findMarked(int x, int bit) {    // some node with this mark in x's tour, or 0
        splay(x);
        if (!(t[x].any & bit)) return 0;
        while (!(t[x].own & bit)) {
            int l = t[x].ch[0];
            x = t[l].any & bit ? l : t[x].ch[1];
        }
        return splay(x);
    }
    void link(int u, int v, int uv, int vu) {   // two vertex nodes, two fresh arc nodes
        int a = startAt(u), b = startAt(v);
        join(join(join(a, uv), b), vu);
    }
    void cut(int uv, int vu) {          // tour = A uv B vu C, in this cyclic order
        startAt(uv);                    // now uv B vu C A
        splay(uv);
        detachChild(uv, 1);
        splay(vu);
        detachChild(vu, 0);
        detachChild(vu, 1);
    }
};
