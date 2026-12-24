#pragma once
#include <bits/stdc++.h>
using namespace std;

// Range queries with an idempotent, associative op such as min, max or gcd.
// Memory: about n * log2(n) elements.
template <class T, class Op>
struct SparseTable {
    Op op;
    vector<vector<T>> t;  // t[k][i] = op of the 2^k elements a[i], ..., a[i + 2^k - 1]

    SparseTable(const vector<T>& a, Op op) : op(op), t{a} {
        int n = a.size();
        for (int k = 1; (1 << k) <= n; k++) {
            int half = 1 << (k - 1);
            t.push_back(vector<T>(n - 2 * half + 1));
            for (int i = 0; i + 2 * half <= n; i++)
                t[k][i] = op(t[k - 1][i], t[k - 1][i + half]);
        }
    }
    T query(int l, int r) const {  // over a[l], ..., a[r-1]; needs l < r
        int k = 31 - __builtin_clz(r - l);  // largest k with 2^k <= r - l
        return op(t[k][l], t[k][r - (1 << k)]);
    }
};
