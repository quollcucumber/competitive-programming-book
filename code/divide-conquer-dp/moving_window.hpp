#pragma once
#include <bits/stdc++.h>
using namespace std;

// cost(j, i) = number of inversions inside a[j..i-1].
// Values must be compressed to 0..m-1. The window moves one step at a time.
struct InversionWindow {
    const vector<int>& a;
    vector<int> tree;                  // Fenwick tree: how often each value is present
    int l = 0, r = 0, size = 0;        // the window is a[l..r-1]
    long long inversions = 0;

    InversionWindow(const vector<int>& a, int m) : a(a), tree(m + 1) {}
    void change(int v, int d) {
        size += d;
        for (int i = v + 1; i < (int)tree.size(); i += i & -i) tree[i] += d;
    }
    int below(int v) const {           // elements of the window with value < v
        int s = 0;
        for (int i = v; i > 0; i -= i & -i) s += tree[i];
        return s;
    }
    int above(int v) const { return size - below(v + 1); }

    long long operator()(int j, int i) {
        while (l > j) l--, inversions += below(a[l]), change(a[l], 1);
        while (r < i) inversions += above(a[r]), change(a[r], 1), r++;
        while (l < j) change(a[l], -1), inversions -= below(a[l]), l++;
        while (r > i) r--, change(a[r], -1), inversions -= above(a[r]);
        return inversions;
    }
};
