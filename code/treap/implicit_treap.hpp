#pragma once
#include <bits/stdc++.h>
using namespace std;

// A sequence with insert, erase, reverse, range add and range sum.
// Positions are 0-based and ranges are half-open: [from, to).
struct SequenceTreap {
    struct Node {
        long long val, sum, add;  // add and rev still have to be passed to the children
        unsigned prio;
        int left, right, size;
        bool rev;
    };
    vector<Node> a{{0, 0, 0, 0, 0, 0, 0, false}};
    int root = 0;
    mt19937 rng{random_device{}()};

    int newNode(long long v) {
        a.push_back({v, v, 0, (unsigned)rng(), 0, 0, 1, false});
        return (int)a.size() - 1;
    }
    void applyAdd(int t, long long d) {
        if (t == 0) return;
        a[t].val += d;
        a[t].sum += d * a[t].size;
        a[t].add += d;
    }
    void applyReverse(int t) {
        if (t == 0) return;
        swap(a[t].left, a[t].right);
        a[t].rev ^= 1;
    }
    void push(int t) {  // call before looking at the children of t
        for (int c : {a[t].left, a[t].right}) {
            if (a[t].add) applyAdd(c, a[t].add);
            if (a[t].rev) applyReverse(c);
        }
        a[t].add = 0;
        a[t].rev = false;
    }
    void pull(int t) {  // call after changing the children of t
        const Node &l = a[a[t].left], &r = a[a[t].right];
        a[t].size = l.size + 1 + r.size;
        a[t].sum = l.sum + a[t].val + r.sum;
    }
    // {first k elements, the rest}
    pair<int, int> split(int t, int k) {
        if (t == 0) return {0, 0};
        push(t);
        int before = a[a[t].left].size;
        if (before < k) {
            auto [l, r] = split(a[t].right, k - before - 1);
            a[t].right = l;
            pull(t);
            return {t, r};
        } else {
            auto [l, r] = split(a[t].left, k);
            a[t].left = r;
            pull(t);
            return {l, t};
        }
    }
    int merge(int l, int r) {  // l followed by r
        if (l == 0 || r == 0) return l + r;
        if (a[l].prio > a[r].prio) {
            push(l);
            a[l].right = merge(a[l].right, r);
            pull(l);
            return l;
        } else {
            push(r);
            a[r].left = merge(l, a[r].left);
            pull(r);
            return r;
        }
    }
    // Cuts out [from, to), lets f look at or change that piece, puts it back.
    template <class F> void onRange(int from, int to, F f) {
        auto [l, rest] = split(root, from);
        auto [mid, r] = split(rest, to - from);
        f(mid);
        root = merge(merge(l, mid), r);
    }
    void insert(int pos, long long v) {  // v will stand at position pos
        auto [l, r] = split(root, pos);
        root = merge(merge(l, newNode(v)), r);
    }
    void erase(int from, int to) { onRange(from, to, [&](int& mid) { mid = 0; }); }
    void reverse(int from, int to) {
        onRange(from, to, [&](int mid) { applyReverse(mid); });
    }
    void add(int from, int to, long long d) {
        onRange(from, to, [&](int mid) { applyAdd(mid, d); });
    }
    long long sum(int from, int to) {
        long long answer = 0;
        onRange(from, to, [&](int mid) { answer = a[mid].sum; });
        return answer;
    }
    void write(int t, vector<long long>& out) {  // appends the sequence below t
        if (t == 0) return;
        push(t);
        write(a[t].left, out);
        out.push_back(a[t].val);
        write(a[t].right, out);
    }
};
