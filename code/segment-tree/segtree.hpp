#pragma once
#include <bits/stdc++.h>
using namespace std;

// M supplies a type T, the neutral element M::e(), and an associative M::op(a, b).
template <class M> struct SegTree {
    using T = typename M::T;
    int n, size = 1;   // size = number of leaves, a power of two
    vector<T> t;       // leaf i is t[size + i]; t[1] is the root
    explicit SegTree(const vector<T>& a) : n(a.size()) {
        while (size < n) size *= 2;
        t.assign(2 * size, M::e());
        for (int i = 0; i < n; i++) t[size + i] = a[i];
        for (int v = size - 1; v >= 1; v--) t[v] = M::op(t[2 * v], t[2 * v + 1]);
    }
    void set(int pos, const T& x) {
        int v = size + pos;
        t[v] = x;
        for (v /= 2; v >= 1; v /= 2) t[v] = M::op(t[2 * v], t[2 * v + 1]);
    }
    T get(int pos) const { return t[size + pos]; }
    T query(int l, int r) const {  // a[l] op a[l + 1] op ... op a[r - 1]
        T left = M::e(), right = M::e();
        for (l += size, r += size; l < r; l /= 2, r /= 2) {
            if (l % 2 == 1) left = M::op(left, t[l++]);     // l is a right child
            if (r % 2 == 1) right = M::op(t[--r], right);   // r - 1 is a left child
        }
        return M::op(left, right);
    }
};
