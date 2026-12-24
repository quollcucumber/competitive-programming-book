#pragma once
#include <bits/stdc++.h>
using namespace std;

// Doubly linked list over the ids 1..n. Id 0 is a dummy: next[0] is the first
// element, prev[0] the last, and both are 0 when the list is empty.
struct LinkedList {
    vector<int> prev, next;

    explicit LinkedList(int n) : prev(n + 1), next(n + 1) {}  // starts empty
    void insertAfter(int p, int v) {  // v must not be in the list; p = 0 means the front
        int q = next[p];
        prev[v] = p;
        next[v] = q;
        next[p] = v;
        prev[q] = v;
    }
    void erase(int v) {
        next[prev[v]] = next[v];
        prev[next[v]] = prev[v];
    }
    void restore(int v) {  // undoes erase(v); undo erasures in reverse order
        next[prev[v]] = v;
        prev[next[v]] = v;
    }
};
