#pragma once
#include <bits/stdc++.h>
using namespace std;

// M supplies: S, e(), op(a, b)           values and how to combine them
//             F, id()                    tags and the tag that does nothing
//             apply(f, s)                the value s after f hits its whole range
//             compose(newer, older)      the tag for "first older, then newer"
template <class M> struct LazySegTree {
    using S = typename M::S;
    using F = typename M::F;
    int n;
    vector<S> s;
    vector<F> tag;  // tag[v]: already included in s[v], not yet in the children
    explicit LazySegTree(const vector<S>& a)
        : n(a.size()), s(4 * a.size() + 4, M::e()), tag(4 * a.size() + 4, M::id()) {
        if (n > 0) build(1, 0, n, a);
    }
    void build(int v, int lo, int hi, const vector<S>& a) {
        if (hi - lo == 1) { s[v] = a[lo]; return; }
        int mid = (lo + hi) / 2;
        build(2 * v, lo, mid, a);
        build(2 * v + 1, mid, hi, a);
        s[v] = M::op(s[2 * v], s[2 * v + 1]);
    }
    void hit(int v, const F& f) {
        s[v] = M::apply(f, s[v]);
        tag[v] = M::compose(f, tag[v]);  // f is the newer one
    }
    void push(int v) {
        hit(2 * v, tag[v]);
        hit(2 * v + 1, tag[v]);
        tag[v] = M::id();
    }
    void update(int v, int lo, int hi, int l, int r, const F& f) {
        if (r <= lo || hi <= l) return;
        if (l <= lo && hi <= r) { hit(v, f); return; }
        push(v);  // older tags go down before f does
        int mid = (lo + hi) / 2;
        update(2 * v, lo, mid, l, r, f);
        update(2 * v + 1, mid, hi, l, r, f);
        s[v] = M::op(s[2 * v], s[2 * v + 1]);
    }
    S query(int v, int lo, int hi, int l, int r) {
        if (r <= lo || hi <= l) return M::e();
        if (l <= lo && hi <= r) return s[v];
        push(v);
        int mid = (lo + hi) / 2;
        return M::op(query(2 * v, lo, mid, l, r), query(2 * v + 1, mid, hi, l, r));
    }
    void update(int l, int r, const F& f) { if (l < r) update(1, 0, n, l, r, f); }
    S query(int l, int r) { return l < r ? query(1, 0, n, l, r) : M::e(); }
};
