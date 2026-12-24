#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "splay.hpp"

// Sorted multiset; val is the key, so the sequence order is the sorted order.
struct SplaySet : Splay {
    int root = 0;

    // Number of keys < x. The last node visited is splayed, which pays for the descent.
    int countLess(long long x) {
        int t = root, last = 0, answer = 0;
        while (t) {
            last = t;
            if (a[t].val < x) { answer += a[a[t].child[0]].size + 1; t = a[t].child[1]; }
            else t = a[t].child[0];
        }
        if (last) { splay(last); root = last; }
        return answer;
    }
    void insert(long long x) {
        auto [l, r] = split(root, countLess(x));
        root = join(join(l, newNode(x)), r);
    }
    bool erase(long long x) {  // one copy; false if x is absent
        int k = countLess(x);
        if (k == a[root].size) return false;
        root = kth(root, k);
        if (a[root].val != x) return false;
        int l = a[root].child[0], r = a[root].child[1];
        a[l].parent = a[r].parent = 0;
        root = join(l, r);
        return true;
    }
};
