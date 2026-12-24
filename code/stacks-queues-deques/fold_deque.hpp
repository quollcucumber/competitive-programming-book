#pragma once
#include <bits/stdc++.h>
using namespace std;

// Like FoldQueue, but elements can enter and leave at both ends.
template <class T, class Op>
struct FoldDeque {
    Op op;
    vector<pair<T, T>> left, right;  // (element, op of the stack up to here)

    explicit FoldDeque(Op op) : op(op) {}
    int size() const { return left.size() + right.size(); }

    void pushFront(const T& x) {
        left.push_back({x, left.empty() ? x : op(x, left.back().second)});
    }
    void pushBack(const T& x) {
        right.push_back({x, right.empty() ? x : op(right.back().second, x)});
    }
    void popFront() {  // needs size() > 0
        if (left.empty()) rebuild((size() + 1) / 2);
        left.pop_back();
    }
    void popBack() {  // needs size() > 0
        if (right.empty()) rebuild(size() / 2);
        right.pop_back();
    }
    void rebuild(int leftSize) {  // share the elements out again
        vector<T> all;
        for (int i = (int)left.size() - 1; i >= 0; i--) all.push_back(left[i].first);
        for (auto& e : right) all.push_back(e.first);
        left.clear();
        right.clear();
        for (int i = leftSize - 1; i >= 0; i--) pushFront(all[i]);
        for (int i = leftSize; i < (int)all.size(); i++) pushBack(all[i]);
    }
    T fold() const {  // needs size() > 0
        if (left.empty()) return right.back().second;
        if (right.empty()) return left.back().second;
        return op(left.back().second, right.back().second);
    }
};
