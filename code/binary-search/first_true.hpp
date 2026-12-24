#pragma once
#include <bits/stdc++.h>
using namespace std;

// ok must be false up to some point and true from there on.
// Needs lo < hi, ok(lo) false and ok(hi) true. These two are trusted, never called.
// Returns the smallest x with ok(x) true.
template <class F>
long long firstTrue(long long lo, long long hi, F ok) {
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;    // strictly between lo and hi
        if (ok(mid)) hi = mid;
        else lo = mid;
    }
    return hi;                                 // and lo = hi - 1 is the last false
}
