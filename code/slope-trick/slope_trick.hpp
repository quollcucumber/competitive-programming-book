#pragma once
#include <bits/stdc++.h>
using namespace std;

// f(x) = low + sum of max(0, l - x) over l in L + sum of max(0, x - r) over r in R,
// where every l <= every r. Starts as f = 0. Stored values are off by addL and addR.
struct SlopeTrick {
    static constexpr long long INF = 4e18;
    long long low = 0, addL = 0, addR = 0;
    priority_queue<long long> L;
    priority_queue<long long, vector<long long>, greater<long long>> R;

    long long left() { return L.empty() ? -INF : L.top() + addL; }    // f is smallest
    long long right() { return R.empty() ? INF : R.top() + addR; }    // on [left, right]
    void addRising(long long a) {              // f(x) += max(0, x - a)
        low += max(0LL, left() - a);
        L.push(a - addL);
        long long l = left();
        L.pop(), R.push(l - addR);
    }
    void addFalling(long long a) {             // f(x) += max(0, a - x)
        low += max(0LL, a - right());
        R.push(a - addR);
        long long r = right();
        R.pop(), L.push(r - addL);
    }
    void addAbs(long long a) { addRising(a), addFalling(a); }         // f(x) += |x - a|
    void prefixMin() { R = {}, addR = 0; }     // f(x) = min of f(y) over y <= x
    void suffixMin() { L = {}, addL = 0; }     // f(x) = min of f(y) over y >= x
    void window(long long lo, long long hi) {  // f(x) = min of f(y), x-hi <= y <= x-lo
        addL += lo, addR += hi;
    }
    void add(SlopeTrick& o) {                  // f += o, which is emptied
        if (L.size() + R.size() < o.L.size() + o.R.size()) swap(*this, o);
        low += o.low;
        for (; !o.L.empty(); o.L.pop()) addFalling(o.left());
        for (; !o.R.empty(); o.R.pop()) addRising(o.right());
    }
};
