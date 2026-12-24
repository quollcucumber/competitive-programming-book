#pragma once
#include <bits/stdc++.h>
using namespace std;

// Multisets of keys 0..C-1. Version 0 is the empty multiset.
struct PersistentCount {
    struct Node { int left = 0, right = 0, cnt = 0; };
    int C;
    vector<Node> t{Node()};             // node 0 is the empty tree for every interval

    explicit PersistentCount(int keys) : C(keys) {}

    int insert(int x, int key) { return insert(x, 0, C, key); }
    int insert(int x, int lo, int hi, int key) {
        Node y = t[x];
        y.cnt++;
        if (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (key < mid) y.left = insert(y.left, lo, mid, key);
            else y.right = insert(y.right, mid, hi, key);
        }
        t.push_back(y);
        return (int)t.size() - 1;
    }

    // k-th smallest (from 0) of the multiset "all of plus, without all of minus".
    int kth(vector<int> plus, vector<int> minus, int k) const {
        int lo = 0, hi = C;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2, c = 0;       // c = elements in the left half
            for (int x : plus) c += t[t[x].left].cnt;
            for (int x : minus) c -= t[t[x].left].cnt;
            bool goRight = k >= c;
            if (goRight) { k -= c; lo = mid; } else hi = mid;
            for (int& x : plus) x = goRight ? t[x].right : t[x].left;
            for (int& x : minus) x = goRight ? t[x].right : t[x].left;
        }
        return lo;
    }

    int countLess(int x, int key) const {         // elements < key in version x
        int lo = 0, hi = C, res = 0;
        if (key >= C) return t[x].cnt;
        while (x && hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (key < mid) { x = t[x].left; hi = mid; }
            else { res += t[t[x].left].cnt; x = t[x].right; lo = mid; }
        }
        return res;
    }
};
