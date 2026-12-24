#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "fenwick-tree/fenwick.hpp"

// Needs every a[i] >= 0 and k >= 1. Returns the smallest position p with
// a[0] + ... + a[p] >= k, or n if the whole array sums to less than k.
int fenwickKth(const Fenwick& f, long long k) {
    int taken = 0;  // the first `taken` elements sum to less than the original k
    int step = 1;
    while (2 * step <= f.n) step *= 2;
    for (; step > 0; step /= 2) {
        if (taken + step <= f.n && f.t[taken + step] < k) {
            taken += step;
            k -= f.t[taken];  // what is still missing
        }
    }
    return taken;  // 0-based position of the next element
}
