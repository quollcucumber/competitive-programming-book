#pragma once
#include <bits/stdc++.h>
using namespace std;

// Multiset of keys as a treap. Node 0 is the empty tree.
struct Treap {
    struct Node { long long key; unsigned prio; int left, right, size; };
    vector<Node> a{{0, 0, 0, 0, 0}};
    int root = 0;
    mt19937 rng{random_device{}()};

    int newNode(long long x) {
        a.push_back({x, (unsigned)rng(), 0, 0, 1});
        return (int)a.size() - 1;
    }
    void pull(int t) { a[t].size = a[a[t].left].size + 1 + a[a[t].right].size; }

    // {keys < x, keys >= x}
    pair<int, int> split(int t, long long x) {
        if (t == 0) return {0, 0};
        if (a[t].key < x) {
            auto [l, r] = split(a[t].right, x);
            a[t].right = l;
            pull(t);
            return {t, r};
        } else {
            auto [l, r] = split(a[t].left, x);
            a[t].left = r;
            pull(t);
            return {l, t};
        }
    }
    // Every key of l must be <= every key of r.
    int merge(int l, int r) {
        if (l == 0 || r == 0) return l + r;
        if (a[l].prio > a[r].prio) {
            a[l].right = merge(a[l].right, r);
            pull(l);
            return l;
        } else {
            a[r].left = merge(l, a[r].left);
            pull(r);
            return r;
        }
    }
    void insert(long long x) {
        auto [l, r] = split(root, x);
        root = merge(merge(l, newNode(x)), r);
    }
    void erase(long long x) {  // one copy, if present
        auto [l, rest] = split(root, x);
        auto [same, r] = split(rest, x + 1);  // integer keys: same holds exactly the x's
        same = merge(a[same].left, a[same].right);  // drop the top node of same
        root = merge(merge(l, same), r);
    }
    int countLess(long long x) const {
        int t = root, answer = 0;
        while (t) {
            if (a[t].key < x) { answer += a[a[t].left].size + 1; t = a[t].right; }
            else t = a[t].left;
        }
        return answer;
    }
    long long kth(int k) const {  // 0-based, needs 0 <= k < size
        int t = root;
        while (true) {
            int before = a[a[t].left].size;
            if (k < before) t = a[t].left;
            else if (k == before) return a[t].key;
            else { k -= before + 1; t = a[t].right; }
        }
    }
};
