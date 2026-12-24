#pragma once
#include <bits/stdc++.h>
using namespace std;

// Array of n values from [0, C), all 0 at first. Works online.
struct DynamicKth {
    struct Node { int left = 0, right = 0, cnt = 0; };
    int n, C;
    vector<Node> t{Node()};               // node 0 is the empty tree
    vector<int> root, a;                  // root[i]: value counts of Fenwick node i

    DynamicKth(int n, int C) : n(n), C(C), root(n + 1), a(n) {
        for (int i = 0; i < n; i++) change(i, 0, 1);
    }
    void change(int pos, int v, int d) {  // d more copies of v at position pos
        for (int i = pos + 1; i <= n; i += i & -i) {
            if (!root[i]) { root[i] = t.size(); t.push_back(Node()); }
            int x = root[i], lo = 0, hi = C;
            while (true) {
                t[x].cnt += d;
                if (hi - lo == 1) break;
                int mid = (lo + hi) / 2;
                bool left = v < mid;
                if (!(left ? t[x].left : t[x].right)) {
                    (left ? t[x].left : t[x].right) = t.size();
                    t.push_back(Node());
                }
                x = left ? t[x].left : t[x].right;
                (left ? hi : lo) = mid;
            }
        }
    }
    void set(int pos, int v) { change(pos, a[pos], -1); a[pos] = v; change(pos, v, 1); }

    // k-th smallest among positions l..r-1, with 0 <= k < r - l
    int kth(int l, int r, int k) const {
        vector<int> plus, minus;
        for (int i = r; i > 0; i -= i & -i) plus.push_back(root[i]);
        for (int i = l; i > 0; i -= i & -i) minus.push_back(root[i]);
        int lo = 0, hi = C;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2, c = 0;
            for (int x : plus) c += t[t[x].left].cnt;
            for (int x : minus) c -= t[t[x].left].cnt;
            bool left = k < c;
            if (!left) k -= c;
            for (int& x : plus) x = left ? t[x].left : t[x].right;
            for (int& x : minus) x = left ? t[x].left : t[x].right;
            (left ? hi : lo) = mid;
        }
        return lo;
    }
};
