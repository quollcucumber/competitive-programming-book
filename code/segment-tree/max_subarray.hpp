#pragma once
#include <bits/stdc++.h>
using namespace std;

struct MaxSubarray {
    struct T {
        long long sum, pre, suf, best;  // pre, suf and best may use zero elements
    };
    static T e() { return {0, 0, 0, 0}; }
    static T leaf(long long x) {
        long long y = max(x, 0LL);
        return {x, y, y, y};
    }
    static T op(const T& a, const T& b) {
        return {a.sum + b.sum,
                max(a.pre, a.sum + b.pre),
                max(b.suf, b.sum + a.suf),
                max({a.best, b.best, a.suf + b.pre})};
    }
};
