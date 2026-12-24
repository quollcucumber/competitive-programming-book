#pragma once
#include <bits/stdc++.h>
using namespace std;

// f on the integers l..r (both included) strictly decreases, may then stay at its
// minimum for a while, and then strictly increases. Returns the first minimum.
template <class F>
long long valleyMin(long long l, long long r, F f) {
    long long lo = l - 1, hi = r;              // lo: still going down, hi: not going down
    while (hi - lo > 1) {
        long long mid = lo + (hi - lo) / 2;
        if (f(mid) <= f(mid + 1)) hi = mid;
        else lo = mid;
    }
    return hi;
}
