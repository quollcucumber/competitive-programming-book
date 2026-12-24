#pragma once
#include <bits/stdc++.h>
using namespace std;

// Combines a[l], ..., a[r] in order with at most two applications of op.
// op must be associative; it does not have to be commutative or idempotent.
template <class T, class Op>
struct SqrtTree {
    struct Layer {
        int k, s;                       // blocks of size 2^k, cut into pieces of size 2^s
        vector<T> pre, suf, between;
    };
    vector<T> a;
    Op op;
    vector<Layer> layers;
    vector<int> layerOf;                // layerOf[h]: the layer with s <= h < k

    SqrtTree(vector<T> v, Op op_) : a(v), op(op_) {
        int n = a.size(), k = 0;
        while ((1 << k) < n) k++;
        layerOf.assign(k + 1, 0);
        while (k > 0) {
            int s = k == 1 ? 0 : (k + 1) / 2;
            for (int h = s; h < k; h++) layerOf[h] = layers.size();
            layers.push_back(makeLayer(k, s));
            k = s;                      // the pieces are the blocks of the next layer
        }
    }
    Layer makeLayer(int k, int s) {
        int n = a.size(), piece = 1 << s, cnt = 1 << (k - s);
        Layer L{k, s, a, a, vector<T>(k == 1 ? 0 : n, a[0])};
        for (int i = 0; i < n; i++)
            if (i % piece != 0) L.pre[i] = op(L.pre[i - 1], a[i]);
        for (int i = n - 2; i >= 0; i--)
            if (i % piece != piece - 1) L.suf[i] = op(a[i], L.suf[i + 1]);
        if (k == 1) return L;           // two pieces of one element: nothing between
        for (int b = 0; b < n; b += 1 << k)
            for (int i = 0; i < cnt; i++)
                for (int j = i; j < cnt; j++) {      // pieces i..j of the block at b
                    int end = b + (j + 1) * piece - 1;
                    if (end >= n) break;             // unfinished piece: never needed
                    T whole = L.pre[end];            // all of piece j
                    int at = b + i * cnt + j;
                    L.between[at] = i == j ? whole : op(L.between[at - 1], whole);
                }
        return L;
    }
    T query(int l, int r) const {       // 0 <= l <= r < n
        if (l == r) return a[l];
        const Layer& L = layers[layerOf[31 - __builtin_clz(l ^ r)]];
        int b = l >> L.k << L.k, i = (l - b) >> L.s, j = (r - b) >> L.s;
        if (j - i == 1) return op(L.suf[l], L.pre[r]);
        const T& mid = L.between[b + ((i + 1) << (L.k - L.s)) + j - 1];
        return op(op(L.suf[l], mid), L.pre[r]);
    }
};
