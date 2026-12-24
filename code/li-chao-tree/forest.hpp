#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many trees over all integers x with LO <= x < HI, for minimum queries.
// A tree is the index of its root; 0 is the empty tree.
struct LiChaoForest {
    static constexpr long long INF = 4e18;
    struct Node { long long a, b; int left = 0, right = 0; };
    long long LO, HI;
    vector<Node> t{{0, INF}};
    vector<int> unused;                   // nodes given back by merge

    LiChaoForest(long long lo, long long hi) : LO(lo), HI(hi) {}
    long long at(const Node& v, long long x) const { return v.a * x + v.b; }

    int addLine(int root, long long a, long long b) { return insert(root, LO, HI, a, b); }
    int newNode(long long a, long long b) {
        if (unused.empty()) { t.push_back({a, b}); return t.size() - 1; }
        int x = unused.back(); unused.pop_back();
        t[x] = {a, b};
        return x;
    }
    int insert(int x, long long lo, long long hi, long long a, long long b) {
        if (!x) return newNode(a, b);
        long long mid = lo + (hi - lo) / 2;
        if (a * mid + b < at(t[x], mid)) { swap(a, t[x].a); swap(b, t[x].b); }
        if (hi - lo == 1) return x;
        if (a * lo + b < at(t[x], lo)) {
            int c = insert(t[x].left, lo, mid, a, b);      // may move the vector t
            t[x].left = c;
        } else if (a * (hi - 1) + b < at(t[x], hi - 1)) {
            int c = insert(t[x].right, mid, hi, a, b);
            t[x].right = c;
        }
        return x;
    }

    // Returns the tree with the lines of both. x and y must not be used afterwards.
    int merge(int x, int y) { return merge(x, y, LO, HI); }
    int merge(int x, int y, long long lo, long long hi) {
        if (!x || !y) return x + y;
        long long mid = lo + (hi - lo) / 2;
        int l = 0, r = 0;
        if (hi - lo > 1) {
            l = merge(t[x].left, t[y].left, lo, mid);
            r = merge(t[x].right, t[y].right, mid, hi);
        }
        t[x].left = l; t[x].right = r;
        unused.push_back(y);
        return insert(x, lo, hi, t[y].a, t[y].b);
    }

    long long query(int root, long long p) const {         // LO <= p < HI
        long long best = INF, lo = LO, hi = HI;
        for (int x = root; x; ) {
            best = min(best, at(t[x], p));
            long long mid = lo + (hi - lo) / 2;
            if (p < mid) { x = t[x].left; hi = mid; }
            else { x = t[x].right; lo = mid; }
        }
        return best;
    }
};
