#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many multisets of keys 0..C-1. A multiset is a root index; 0 is the empty multiset.
struct CountForest {
    struct Node { int left = 0, right = 0; long long cnt = 0; };
    int C;
    vector<Node> t{Node()};
    vector<int> unused;                       // indices of nodes that were thrown away

    explicit CountForest(int size) : C(size) {}

    int newNode() {
        if (unused.empty()) { t.push_back(Node()); return (int)t.size() - 1; }
        int x = unused.back();
        unused.pop_back();
        t[x] = Node();
        return x;
    }
    bool isLeaf(int x) const { return !t[x].left && !t[x].right; }

    int single(int key) { return single(key, 0, C); }
    int single(int key, int lo, int hi) {     // the multiset {key}
        int x = newNode();
        t[x].cnt = 1;
        if (hi - lo == 1) return x;
        int mid = (lo + hi) / 2;
        int y = key < mid ? single(key, lo, mid) : single(key, mid, hi);
        (key < mid ? t[x].left : t[x].right) = y;
        return x;
    }

    int merge(int a, int b) {                 // a and b must not be used afterwards
        if (!a || !b) return a + b;           // at least one is 0: return the other
        t[a].cnt += t[b].cnt;
        t[a].left = merge(t[a].left, t[b].left);
        t[a].right = merge(t[a].right, t[b].right);
        unused.push_back(b);
        return a;
    }

    long long countLess(int x, int key) const {     // how many elements are < key
        long long res = 0;
        int lo = 0, hi = C;
        if (key >= C) return t[x].cnt;
        while (x && hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (key < mid) { x = t[x].left; hi = mid; }
            else { res += t[t[x].left].cnt; x = t[x].right; lo = mid; }
        }
        return res;
    }

    int kth(int x, long long k) const {       // k-th smallest, 0 <= k < t[x].cnt
        int lo = 0, hi = C;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            long long c = t[t[x].left].cnt;
            if (k < c) { x = t[x].left; hi = mid; }
            else { k -= c; x = t[x].right; lo = mid; }
        }
        return lo;
    }
};
