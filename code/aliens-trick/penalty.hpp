#pragma once
#include <bits/stdc++.h>
using namespace std;

// f(k) = smallest cost with exactly k pieces: integer valued and convex in k.
// solve(L) returns {smallest cost + L * pieces, fewest pieces that reach it}.
// Needs lo <= f(k-1) - f(k), and hi >= f(k) - f(k+1). Returns {f(k), the L used}.
template <class Solve>
pair<long long, long long> exactly(long long k, long long lo, long long hi, Solve solve) {
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;     // rounds down for negative numbers too
        if (solve(mid).second <= k) hi = mid;
        else lo = mid + 1;
    }
    return {solve(lo).first - lo * k, lo};      // k, not the count that solve reported
}
