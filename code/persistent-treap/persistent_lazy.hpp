#pragma once
#include <bits/stdc++.h>
using namespace std;

// Persistent sequence of numbers with range reverse and range sum. Ranges are [from, to).
struct PersistentSequence {
    struct Node { int left, right, size; bool rev; long long val, sum; };
    vector<Node> a{{0, 0, 0, false, 0, 0}};
    mt19937_64 rng{random_device{}()};

    int make(int left, long long val, int right) {
        a.push_back({left, right, a[left].size + 1 + a[right].size, false, val,
                     a[left].sum + val + a[right].sum});
        return (int)a.size() - 1;
    }
    int reversed(int t) {  // a new node for the reversed subtree; t stays as it was
        if (t == 0) return 0;
        Node v = a[t];
        swap(v.left, v.right);
        v.rev ^= 1;
        a.push_back(v);
        return (int)a.size() - 1;
    }
    Node opened(int t) {   // the node t with its flag passed on to copies of its children
        Node v = a[t];
        if (v.rev) {
            v.left = reversed(v.left);
            v.right = reversed(v.right);
            v.rev = false;
        }
        return v;
    }
    int build(const vector<long long>& s, int from, int to) {
        if (from == to) return 0;
        int mid = (from + to) / 2;
        int l = build(s, from, mid), r = build(s, mid + 1, to);
        return make(l, s[mid], r);
    }
    pair<int, int> split(int t, int k) {
        if (t == 0) return {0, 0};
        if (k <= 0) return {0, t};          // saves copying when nothing is cut
        if (k >= a[t].size) return {t, 0};
        Node v = opened(t);
        int before = a[v.left].size;
        if (before < k) {
            auto [l, r] = split(v.right, k - before - 1);
            return {make(v.left, v.val, l), r};
        } else {
            auto [l, r] = split(v.left, k);
            return {l, make(r, v.val, v.right)};
        }
    }
    int merge(int l, int r) {
        if (l == 0 || r == 0) return l + r;
        long long sl = a[l].size, sr = a[r].size;
        if ((long long)(rng() % (sl + sr)) < sl) {
            Node v = opened(l);
            return make(v.left, v.val, merge(v.right, r));
        }
        Node v = opened(r);
        return make(merge(l, v.left), v.val, v.right);
    }
    int reverse(int t, int from, int to) {
        auto [l, rest] = split(t, from);
        auto [mid, r] = split(rest, to - from);
        return merge(merge(l, reversed(mid)), r);
    }
    long long sum(int t, int from, int to) const {  // makes no new nodes
        if (from <= 0 && to >= a[t].size) return a[t].sum;
        if (t == 0 || from >= to || to <= 0 || from >= a[t].size) return 0;
        int l = a[t].left, r = a[t].right;
        if (a[t].rev) return sumFlipped(t, from, to);
        int here = a[l].size;
        return sum(l, from, to) + (from <= here && here < to ? a[t].val : 0) +
               sum(r, from - here - 1, to - here - 1);
    }
    // The children of a flagged node are stored un-reversed: mirror the range for them.
    long long sumFlipped(int t, int from, int to) const {
        int l = a[t].left, r = a[t].right, here = a[l].size, right = a[r].size;
        long long answer = from <= here && here < to ? a[t].val : 0;
        answer += sum(l, here - to, here - from);
        answer += sum(r, right - (to - here - 1), right - (from - here - 1));
        return answer;
    }
};
