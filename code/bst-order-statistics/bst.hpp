#pragma once
#include <bits/stdc++.h>
using namespace std;

// Binary search tree holding a multiset of keys. Node 0 is the empty tree.
struct Bst {
    struct Node { long long key; int left, right, size, height; };
    vector<Node> a{{0, 0, 0, 0, 0}};
    int root = 0;
    virtual ~Bst() {}

    void pull(int t) {  // recompute the stored facts of t from its children
        const Node &l = a[a[t].left], &r = a[a[t].right];
        a[t].size = l.size + 1 + r.size;
        a[t].height = 1 + max(l.height, r.height);
    }
    // Called on every node whose subtree changed, from the bottom up. Returns the node
    // that now stands on top of this subtree. A balanced tree only has to replace this.
    virtual int fix(int t) { pull(t); return t; }

    int insertInto(int t, long long x) {
        if (t == 0) {
            a.push_back({x, 0, 0, 1, 1});
            return (int)a.size() - 1;
        }
        if (x < a[t].key) { int c = insertInto(a[t].left, x); a[t].left = c; }
        else { int c = insertInto(a[t].right, x); a[t].right = c; }
        return fix(t);
    }
    int removeMin(int t, long long& smallest) {  // t != 0
        if (a[t].left == 0) { smallest = a[t].key; return a[t].right; }
        a[t].left = removeMin(a[t].left, smallest);
        return fix(t);
    }
    int eraseFrom(int t, long long x) {  // removes one copy of x if there is one
        if (t == 0) return 0;
        if (x < a[t].key) a[t].left = eraseFrom(a[t].left, x);
        else if (a[t].key < x) a[t].right = eraseFrom(a[t].right, x);
        else if (a[t].left == 0) return a[t].right;
        else if (a[t].right == 0) return a[t].left;
        else a[t].right = removeMin(a[t].right, a[t].key);  // successor moves up into t
        return fix(t);
    }
    void insert(long long x) { root = insertInto(root, x); }
    void erase(long long x) { root = eraseFrom(root, x); }
    int size() const { return a[root].size; }

    int countLess(long long x) const {  // how many keys are < x
        int t = root, answer = 0;
        while (t) {
            if (a[t].key < x) { answer += a[a[t].left].size + 1; t = a[t].right; }
            else t = a[t].left;
        }
        return answer;
    }
    long long kth(int k) const {  // 0-based, needs 0 <= k < size()
        int t = root;
        while (true) {
            int before = a[a[t].left].size;
            if (k < before) t = a[t].left;
            else if (k == before) return a[t].key;
            else { k -= before + 1; t = a[t].right; }
        }
    }
};
