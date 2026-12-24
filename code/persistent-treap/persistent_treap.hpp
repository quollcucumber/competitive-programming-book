#pragma once
#include <bits/stdc++.h>
using namespace std;

// Persistent sequence of characters. A version is the number of its root node.
// Nodes never change after they are made, so old versions stay valid forever.
struct PersistentText {
    struct Node { int left, right, size; char c; };
    vector<Node> a{{0, 0, 0, 0}};
    mt19937_64 rng{random_device{}()};

    int make(int left, char c, int right) {
        a.push_back({left, right, a[left].size + 1 + a[right].size, c});
        return (int)a.size() - 1;
    }
    int build(const string& s, int from, int to) {  // s[from, to), perfectly balanced
        if (from == to) return 0;
        int mid = (from + to) / 2;
        int l = build(s, from, mid), r = build(s, mid + 1, to);
        return make(l, s[mid], r);
    }
    int build(const string& s) { return build(s, 0, s.size()); }

    pair<int, int> split(int t, int k) {  // {first k characters, the rest}
        if (t == 0) return {0, 0};
        Node v = a[t];                    // a copy, because make() can move the vector
        int before = a[v.left].size;
        if (before < k) {
            auto [l, r] = split(v.right, k - before - 1);
            return {make(v.left, v.c, l), r};
        } else {
            auto [l, r] = split(v.left, k);
            return {l, make(r, v.c, v.right)};
        }
    }
    int merge(int l, int r) {
        if (l == 0 || r == 0) return l + r;
        Node x = a[l], y = a[r];
        // The root comes from l with probability size(l) / (size(l) + size(r)).
        if ((long long)(rng() % ((long long)x.size + y.size)) < x.size)
            return make(x.left, x.c, merge(x.right, r));
        return make(merge(l, y.left), y.c, y.right);
    }

    int substring(int t, int from, int to) {  // [from, to) as a version of its own
        int prefix = split(t, to).first;
        return split(prefix, from).second;
    }
    int insert(int t, int pos, int piece) {
        auto [l, r] = split(t, pos);
        return merge(merge(l, piece), r);
    }
    int erase(int t, int from, int to) {
        return merge(split(t, from).first, split(t, to).second);
    }
    char at(int t, int k) const {  // needs 0 <= k < size
        while (true) {
            int before = a[a[t].left].size;
            if (k == before) return a[t].c;
            if (k < before) t = a[t].left;
            else { k -= before + 1; t = a[t].right; }
        }
    }
    void write(int t, string& out) const {
        if (t == 0) return;
        write(a[t].left, out);
        out += a[t].c;
        write(a[t].right, out);
    }
};
