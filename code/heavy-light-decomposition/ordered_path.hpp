#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "heavy-light-decomposition/hld.hpp"

// op is associative, maybe not commutative; op(e, x) = op(x, e) = x.
// fold(u, v) = op(value[u], ..., value[v]) in the order the path is walked from u to v.
template <class T, class Op> struct OrderedPath {
    HeavyLight hld;
    int n;
    Op op;
    T e;
    vector<T> down, up;                              // the same leaves, combined both ways

    OrderedPath(const vector<vector<int>>& adj, const vector<T>& value, Op op_, T e_)
        : hld(adj), n(1), op(op_), e(e_) {
        while (n < hld.n) n *= 2;
        down.assign(2 * n, e); up = down;
        for (int v = 0; v < hld.n; v++) {
            int i = n + hld.pos[v];
            down[i] = up[i] = value[v];
        }
        for (int i = n - 1; i > 0; i--) pull(i);
    }
    void pull(int i) {
        down[i] = op(down[2 * i], down[2 * i + 1]);
        up[i] = op(up[2 * i + 1], up[2 * i]);
    }
    void set(int v, T x) {
        int i = n + hld.pos[v];
        down[i] = up[i] = x;
        while (i /= 2) pull(i);
    }
    T rangeDown(int l, int r) const {                // l, l+1, ..., r-1
        T left = e, right = e;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) left = op(left, down[l++]);
            if (r & 1) right = op(down[--r], right);
        }
        return op(left, right);
    }
    T rangeUp(int l, int r) const {                  // r-1, r-2, ..., l
        T left = e, right = e;
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) left = op(up[l++], left);
            if (r & 1) right = op(right, up[--r]);
        }
        return op(right, left);
    }
    T fold(int u, int v) const {
        T fromU = e, toV = e;
        const auto &head = hld.head, &pos = hld.pos;
        while (head[u] != head[v]) {
            if (hld.depth[head[u]] >= hld.depth[head[v]]) {
                fromU = op(fromU, rangeUp(pos[head[u]], pos[u] + 1));
                u = hld.parent[head[u]];
            } else {
                toV = op(rangeDown(pos[head[v]], pos[v] + 1), toV);
                v = hld.parent[head[v]];
            }
        }
        T middle = pos[u] <= pos[v] ? rangeDown(pos[u], pos[v] + 1)
                                    : rangeUp(pos[v], pos[u] + 1);
        return op(op(fromU, middle), toV);
    }
};
