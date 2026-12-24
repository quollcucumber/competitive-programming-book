#pragma once
#include <bits/stdc++.h>
using namespace std;

// Spanning forest that prefers edges with a later expiry time, kept in a link-cut tree.
// Vertices are nodes 0..n-1 and edge id is node n + id.
struct ExpiryForest {
    struct Node { int ch[2] = {-1, -1}, p = -1, expiry = INT_MAX, low; bool rev = false; };
    int n;
    vector<Node> t;
    vector<pair<int, int>> ends;
    vector<char> inForest;
    ExpiryForest(int n, int maxEdges) : n(n), t(n + maxEdges), ends(maxEdges),
        inForest(maxEdges, 0) {
        for (int i = 0; i < (int)t.size(); i++) t[i].low = i;
    }
    bool connected(int u, int v) {
        if (u == v) return true;
        makeRoot(u);
        access(v);
        return t[u].p != -1;
    }
    void insert(int id, int u, int v, int expiry) {
        ends[id] = {u, v};
        t[n + id].expiry = expiry;
        if (u == v) return;
        if (connected(u, v)) {              // the path u..v is now the splay tree of v
            int weakest = t[v].low;
            if (t[weakest].expiry >= expiry) return;
            erase(weakest - n);
        }
        pull(n + id);
        attach(u, n + id);
        attach(n + id, v);
        inForest[id] = 1;
    }
    void erase(int id) {                    // also called when the edge expires
        if (!inForest[id]) return;
        inForest[id] = 0;
        detach(n + id, ends[id].first);
        detach(n + id, ends[id].second);
    }
private:
    bool top(int x) {
        int p = t[x].p;
        return p == -1 || (t[p].ch[0] != x && t[p].ch[1] != x);
    }
    void pull(int x) {
        t[x].low = x;
        for (int c : t[x].ch)
            if (c != -1 && t[t[c].low].expiry < t[t[x].low].expiry) t[x].low = t[c].low;
    }
    void push(int x) {
        if (!t[x].rev) return;
        swap(t[x].ch[0], t[x].ch[1]);
        for (int c : t[x].ch) if (c != -1) t[c].rev ^= 1;
        t[x].rev = false;
    }
    void rotate(int x) {
        int p = t[x].p, g = t[p].p, d = t[p].ch[1] == x, c = t[x].ch[!d];
        if (!top(p)) t[g].ch[t[g].ch[1] == p] = x;
        t[x].p = g, t[p].p = x;
        t[x].ch[!d] = p, t[p].ch[d] = c;
        if (c != -1) t[c].p = p;
        pull(p), pull(x);
    }
    void splay(int x) {
        for (push(x); !top(x); rotate(x)) {
            int p = t[x].p;
            if (!top(p)) {
                int g = t[p].p;
                push(g), push(p), push(x);
                rotate((t[g].ch[1] == p) == (t[p].ch[1] == x) ? p : x);
            } else push(p), push(x);
        }
    }
    void access(int x) {
        for (int v = x, below = -1; v != -1; below = v, v = t[v].p) {
            splay(v);
            t[v].ch[1] = below;
            pull(v);
        }
        splay(x);
    }
    void makeRoot(int x) { access(x); t[x].rev ^= 1; push(x); }
    void attach(int x, int y) { makeRoot(x); t[x].p = y; }
    void detach(int x, int y) {             // x and y are neighbours
        makeRoot(x);
        access(y);
        t[y].ch[0] = t[x].p = -1;
        pull(y);
    }
};
