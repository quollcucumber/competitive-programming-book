#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range queries with any associative op: O(n log n) build, one op per query.
template <class T, class Op>
struct DisjointSparseTable {
    Op op;
    // Level k has blocks of length 2^(k+1). With m = the middle of i's block:
    // t[k][i] = op of a[m..i] if i >= m, and op of a[i..m-1] if i < m.
    vector<vector<T>> t;

    DisjointSparseTable(const vector<T>& a, Op op) : op(op) {
        int n = a.size();
        t.push_back(a);  // level 0: blocks of two, halves of one element
        for (int half = 2; half < n; half *= 2) {
            vector<T> row(a);
            for (int m = half; m < n; m += 2 * half) {
                for (int i = m - 2; i >= m - half; i--) row[i] = op(a[i], row[i + 1]);
                for (int i = m + 1; i < min(n, m + half); i++)
                    row[i] = op(row[i - 1], a[i]);
            }
            t.push_back(row);
        }
    }
    T query(int l, int r) const {  // over a[l], ..., a[r], BOTH ends included; l <= r
        if (l == r) return t[0][l];
        int k = 31 - __builtin_clz(l ^ r);  // highest bit in which l and r differ
        return op(t[k][l], t[k][r]);
    }
};
