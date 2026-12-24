#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "permutation-tree/leftmost_zero.hpp"

struct PermutationTree {
    struct Node {
        int l, r;                 // positions l..r, both included
        int lo, hi;               // smallest and largest value there
        bool join = false;        // false for cut nodes and for leaves
        vector<int> child;        // from left to right; empty for a leaf
    };
    vector<Node> t;               // nodes 0..n-1 are the leaves
    int root;

    // p must be a permutation of 0..n-1 with n >= 1.
    PermutationTree(const vector<int>& p) {
        int n = p.size();
        LeftmostZero gap(n);      // gap[l] = max(p[l..i]) - min(p[l..i]) - (i - l)
        vector<int> up, down, st; // two monotonic stacks of positions, one stack of nodes
        for (int i = 0; i < n; i++) t.push_back({i, i, p[i], p[i], false, {}});
        for (int i = 0; i < n; i++) {
            if (i > 0) gap.add(0, i - 1, -1);                 // i - l grew by one
            while (!up.empty() && p[up.back()] < p[i]) {      // the maximum rises to p[i]
                int j = up.back(); up.pop_back();
                gap.add(up.empty() ? 0 : up.back() + 1, j, p[i] - p[j]);
            }
            while (!down.empty() && p[down.back()] > p[i]) {  // the minimum falls to p[i]
                int j = down.back(); down.pop_back();
                gap.add(down.empty() ? 0 : down.back() + 1, j, p[j] - p[i]);
            }
            up.push_back(i); down.push_back(i);
            int left = gap.leftmost();                      // longest interval ending at i
            int cur = i;
            while (t[cur].l > left) {
                int top = st.back(); st.pop_back();
                if (t[top].join && together(t[top].child.back(), cur)) {
                    extend(top, cur);                         // one more child
                    cur = top;
                } else if (together(top, cur)) {
                    cur = newNode({top, cur}, true);
                } else {                                      // cut: swallow until it fits
                    vector<int> c{cur, top};
                    int lo = min(t[cur].lo, t[top].lo), hi = max(t[cur].hi, t[top].hi);
                    while (hi - lo != i - t[c.back()].l) {
                        int v = st.back(); st.pop_back();
                        lo = min(lo, t[v].lo), hi = max(hi, t[v].hi);
                        c.push_back(v);
                    }
                    reverse(c.begin(), c.end());
                    cur = newNode(c, false);
                }
            }
            st.push_back(cur);
        }
        root = st.back();
    }
    // Do the neighbouring nodes a and b (a on the left) form an interval together?
    bool together(int a, int b) const {
        return max(t[a].hi, t[b].hi) - min(t[a].lo, t[b].lo) == t[b].r - t[a].l;
    }
    void extend(int v, int c) {
        t[v].r = t[c].r;
        t[v].lo = min(t[v].lo, t[c].lo), t[v].hi = max(t[v].hi, t[c].hi);
        t[v].child.push_back(c);
    }
    int newNode(const vector<int>& children, bool join) {
        t.push_back(t[children[0]]);
        t.back().child.clear();
        t.back().join = join;
        int id = (int)t.size() - 1;
        for (int c : children) extend(id, c);
        return id;
    }
};
