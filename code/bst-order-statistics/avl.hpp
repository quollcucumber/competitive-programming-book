#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "bst.hpp"

// The same tree, but no node has children whose heights differ by more than 1.
struct Avl : Bst {
    int rotateRight(int y) {  // the left child x of y becomes the top
        int x = a[y].left;
        a[y].left = a[x].right;
        a[x].right = y;
        pull(y);  // y is now below x, so it must be recomputed first
        pull(x);
        return x;
    }
    int rotateLeft(int x) {  // mirror image
        int y = a[x].right;
        a[x].right = a[y].left;
        a[y].left = x;
        pull(x);
        pull(y);
        return y;
    }
    int lean(int t) { return a[a[t].left].height - a[a[t].right].height; }

    int fix(int t) override {
        pull(t);
        if (lean(t) == 2) {  // too tall on the left
            if (lean(a[t].left) < 0) a[t].left = rotateLeft(a[t].left);
            return rotateRight(t);
        }
        if (lean(t) == -2) {  // too tall on the right
            if (lean(a[t].right) > 0) a[t].right = rotateRight(a[t].right);
            return rotateLeft(t);
        }
        return t;
    }
};
