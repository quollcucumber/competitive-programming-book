#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "randomised-algorithms/shuffle.hpp"

// The minimum of f(0), ..., f(n-1), n >= 1. less(i, b) says whether f(i) < b and is cheap;
// f(i) is expensive and is called about ln(n) + 1 times on average.
template <class F, class Less>
long long minInRandomOrder(int n, F f, Less less) {
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    randomShuffle(order);
    long long best = f(order[0]);
    for (int i : order)
        if (less(i, best)) best = f(i);
    return best;
}
