#pragma once
#include <bits/stdc++.h>
using namespace std;

// Min-heap (a multiset, really) with deletion by value.
// erase(x) may only be called while x is in the heap.
template <class T>
struct ErasableHeap {
    priority_queue<T, vector<T>, greater<T>> alive, dead;

    void push(const T& x) { alive.push(x); }
    void erase(const T& x) { dead.push(x); }
    int size() const { return alive.size() - dead.size(); }
    const T& top() {  // needs size() > 0
        clean();
        return alive.top();
    }
    void pop() {  // needs size() > 0
        clean();
        alive.pop();
    }
    void clean() {
        while (!dead.empty() && dead.top() == alive.top()) {
            alive.pop();
            dead.pop();
        }
    }
};
