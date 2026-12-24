#pragma once
#include <bits/stdc++.h>
using namespace std;

// Splay trees over sequences. Several trees can live in one Splay object;
// a tree is named by its current root. Node 0 is the empty tree.
struct Splay {
    struct Node {
        int child[2], parent, size;
        bool rev;             // the children still have to be reversed
        long long val, sum;
    };
    vector<Node> a{{{0, 0}, 0, 0, false, 0, 0}};

    int newNode(long long v) {
        a.push_back({{0, 0}, 0, 1, false, v, v});
        return (int)a.size() - 1;
    }
    void pull(int x) {
        const Node &l = a[a[x].child[0]], &r = a[a[x].child[1]];
        a[x].size = l.size + 1 + r.size;
        a[x].sum = l.sum + a[x].val + r.sum;
    }
    void reverseAll(int x) {
        if (x) { swap(a[x].child[0], a[x].child[1]); a[x].rev ^= 1; }
    }
    void push(int x) {
        if (a[x].rev) {
            reverseAll(a[x].child[0]);
            reverseAll(a[x].child[1]);
            a[x].rev = false;
        }
    }
    int sideOf(int x) { return a[a[x].parent].child[1] == x; }  // 1 for a right child
    void attach(int p, int c, int side) {
        a[p].child[side] = c;
        if (c) a[c].parent = p;
    }

    void rotate(int x) {  // moves x above its parent p
        int p = a[x].parent, g = a[p].parent, side = sideOf(x);
        if (g) a[g].child[sideOf(p)] = x;
        a[x].parent = g;
        attach(p, a[x].child[!side], side);  // the middle subtree changes hands
        attach(x, p, !side);
        pull(p);
        pull(x);
    }
    // Makes x the root. No node above x, nor x itself, may have a waiting flag.
    void splayPushed(int x) {
        while (a[x].parent) {
            int p = a[x].parent;
            if (a[p].parent) rotate(sideOf(x) == sideOf(p) ? p : x);  // zig-zig : zig-zag
            rotate(x);
        }
    }
    void splay(int x) {  // x may be any node of any tree
        vector<int> above;
        for (int y = x; y; y = a[y].parent) above.push_back(y);
        for (int i = (int)above.size() - 1; i >= 0; i--) push(above[i]);
        splayPushed(x);
    }
    int positionOf(int x) { splay(x); return a[a[x].child[0]].size; }  // 0-based

    int kth(int root, int k) {  // needs 0 <= k < size; the node found becomes the root
        int x = root;
        while (true) {
            push(x);
            int before = a[a[x].child[0]].size;
            if (k == before) break;
            if (k < before) x = a[x].child[0];
            else { k -= before + 1; x = a[x].child[1]; }
        }
        splayPushed(x);
        return x;
    }
    pair<int, int> split(int root, int k) {  // {first k elements, the rest}
        if (k == 0) return {0, root};
        int x = kth(root, k - 1), r = a[x].child[1];
        a[x].child[1] = 0;
        a[r].parent = 0;
        pull(x);
        return {x, r};
    }
    int join(int l, int r) {  // l followed by r
        if (l == 0) return r;
        int x = kth(l, a[l].size - 1);  // the last element of l has no right child
        attach(x, r, 1);
        pull(x);
        return x;
    }
    int reverseRange(int root, int from, int to) {  // [from, to); returns the new root
        auto [l, rest] = split(root, from);
        auto [mid, r] = split(rest, to - from);
        reverseAll(mid);
        return join(join(l, mid), r);
    }
};
