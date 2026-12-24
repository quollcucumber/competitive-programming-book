#pragma once
#include <bits/stdc++.h>
using namespace std;

// Needs at least two numbers. Works for the whole int range.
long long maxProduct(const vector<int>& a) {
    long long high1 = LLONG_MIN, high2 = LLONG_MIN;  // the two largest, high1 >= high2
    long long low1 = LLONG_MAX, low2 = LLONG_MAX;    // the two smallest, low1 <= low2
    for (long long x : a) {
        if (x > high1) { high2 = high1; high1 = x; }
        else if (x > high2) high2 = x;
        if (x < low1) { low2 = low1; low1 = x; }
        else if (x < low2) low2 = x;
    }
    return max(high1 * high2, low1 * low2);
}
