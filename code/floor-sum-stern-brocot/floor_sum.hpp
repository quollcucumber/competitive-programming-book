#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sum of floor((a*i + b) / m) for i = 0, 1, ..., n - 1.
// Needs n >= 0, m >= 1, a >= 0, b >= 0, and the answer must fit in a long long.
long long floorSum(long long n, long long m, long long a, long long b) {
    long long res = 0;
    while (n > 0) {
        res += (long long)((__int128)n * (n - 1) / 2 * (a / m)) + n * (b / m);
        a %= m;
        b %= m;
        __int128 last = (__int128)a * n + b;  // m times the height of the line at x = n
        n = (long long)(last / m);            // rows that contain at least one point
        b = (long long)(last % m);
        swap(a, m);                           // look at the picture sideways
    }
    return res;
}
