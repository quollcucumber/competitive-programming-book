#pragma once
#include <bits/stdc++.h>
using namespace std;

// Queue that also knows the combined value of its contents, from front to back.
// op must be associative; it need not be commutative and needs no inverse.
template <class T, class Op>
struct FoldQueue {
    Op op;
    vector<pair<T, T>> front;  // (element, op of it and everything behind it in front)
    vector<T> back;            // newest element at the end
    T backFold{};              // op of all of back, meaningful only if back is not empty

    explicit FoldQueue(Op op) : op(op) {}
    int size() const { return front.size() + back.size(); }

    void push(const T& x) {
        backFold = back.empty() ? x : op(backFold, x);
        back.push_back(x);
    }
    void pop() {  // needs size() > 0
        if (front.empty()) {
            while (!back.empty()) {  // turn the back stack over
                T x = back.back();
                back.pop_back();
                front.push_back({x, front.empty() ? x : op(x, front.back().second)});
            }
        }
        front.pop_back();
    }
    T fold() const {  // needs size() > 0
        if (front.empty()) return backFold;
        if (back.empty()) return front.back().second;
        return op(front.back().second, backFold);
    }
};
