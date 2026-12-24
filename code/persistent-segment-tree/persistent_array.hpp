#pragma once
#include <bits/stdc++.h>
using namespace std;

// An array of n values of type T, all equal to T() in version 0. 0 <= pos < n.
template <class T>
struct PersistentArray {
    struct Node { int left = 0, right = 0; T value = T(); };
    int n;
    vector<Node> t{Node()};             // node 0 has itself as both children

    explicit PersistentArray(int size) : n(size) {}

    T get(int x, int pos) const {
        int lo = 0, hi = n;
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2;
            if (pos < mid) { x = t[x].left; hi = mid; }
            else { x = t[x].right; lo = mid; }
        }
        return t[x].value;
    }

    // Returns a new version equal to version x except that position pos holds v.
    int set(int x, int pos, const T& v) {
        int lo = 0, hi = n, root = t.size(), y = root;
        t.push_back(t[x]);              // y is always a fresh copy of the current node
        while (hi - lo > 1) {
            int mid = (lo + hi) / 2, next = t.size();
            bool goRight = pos >= mid;
            t.push_back(Node(t[goRight ? t[y].right : t[y].left]));
            (goRight ? t[y].right : t[y].left) = next;
            (goRight ? lo : hi) = mid;
            y = next;
        }
        t[y].value = v;
        return root;
    }
};
