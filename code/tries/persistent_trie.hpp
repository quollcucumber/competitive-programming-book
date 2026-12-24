#pragma once
#include <bits/stdc++.h>
using namespace std;

struct PersistentTrie {                    // values 0 <= x < 2^B
    static const int B = 30;
    struct Node { int child[2] = {0, 0}; int cnt = 0; };
    vector<Node> t{1};                     // node 0 is the empty trie
    vector<int> root{0};                   // root[i] = version holding a[0..i-1]

    PersistentTrie(const vector<int>& a) {
        t.reserve(a.size() * (B + 1) + 1);
        for (int x : a) {
            int old = root.back();
            int v = t.size();
            t.push_back(t[old]);           // copy the root, then the path below it
            t[v].cnt++;
            root.push_back(v);
            for (int b = B - 1; b >= 0; b--) {
                int c = x >> b & 1;
                old = t[old].child[c];
                int fresh = t.size();
                t.push_back(t[old]);
                t[fresh].cnt++;
                t[v].child[c] = fresh;     // the other child stays shared
                v = fresh;
            }
        }
    }
    // Largest x ^ a[i] for l <= i < r. Needs l < r.
    int maxXor(int l, int r, int x) const {
        int lo = root[l], hi = root[r], best = 0;
        for (int b = B - 1; b >= 0; b--) {
            int c = !(x >> b & 1);
            if (t[t[hi].child[c]].cnt > t[t[lo].child[c]].cnt) best |= 1 << b;
            else c ^= 1;
            lo = t[lo].child[c];
            hi = t[hi].child[c];
        }
        return best;
    }
};
