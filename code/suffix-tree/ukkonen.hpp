#pragma once
#include <bits/stdc++.h>
using namespace std;

// Letters 'a'..'z'; '$' is appended. Node 0 is the root. At most 2(n+1) nodes.
struct SuffixTree {
    static constexpr int OPEN = INT_MAX;        // right end of a leaf edge
    struct Node {
        int l, r;                               // edge from the parent: s[l, r)
        int link = 0;
        array<int, 27> next{};                  // child by first letter, 0 = none
    };
    string s;
    vector<Node> t;
    int node = 0, edge = 0, len = 0;            // active point: len letters below node,
    int pending = 0;                            // on the edge starting with s[edge]

    static int id(char c) { return c == '$' ? 0 : c - 'a' + 1; }
    int edgeLength(int v) const { return min(t[v].r, (int)s.size()) - t[v].l; }
    int newNode(int l, int r) { t.push_back({l, r}); return t.size() - 1; }

    SuffixTree(const string& text) {
        t.reserve(2 * text.size() + 4);
        newNode(0, 0);
        for (char c : text) extend(c);
        extend('$');
    }
    void extend(char c) {
        int i = s.size(), waiting = 0;          // waiting: inner node that needs a link
        s += c;                                 // every open leaf edge grows by itself
        pending++;
        while (pending > 0) {
            if (len == 0) edge = i;
            int v = t[node].next[id(s[edge])];
            if (v && len >= edgeLength(v)) {    // the active point is past this edge
                edge += edgeLength(v), len -= edgeLength(v), node = v;
                continue;
            }
            if (v && s[t[v].l + len] == c) {    // suffix already there: so are the rest
                if (waiting) t[waiting].link = node;
                len++;
                return;
            }
            int from = node;                    // the new leaf hangs below `from`
            if (v) {                            // split the edge into v
                from = newNode(t[v].l, t[v].l + len);
                t[node].next[id(s[edge])] = from;
                t[v].l += len;
                t[from].next[id(s[t[v].l])] = v;
            }
            int leaf = newNode(i, OPEN);        // two steps: newNode may move t
            t[from].next[id(c)] = leaf;
            if (waiting) t[waiting].link = from;
            waiting = v ? from : 0;
            pending--;
            if (node) node = t[node].link;      // go to the next shorter suffix
            else if (len > 0) len--, edge++;
        }
    }
};
