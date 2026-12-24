#pragma once
#include <bits/stdc++.h>
using namespace std;

// a has n >= 1 integers. Returns [l, r) with l < r such that the sum of
// a[l..r-1] is divisible by n. Such a block always exists.
pair<int, int> divisibleBlock(const vector<long long>& a) {
    long long n = a.size(), rem = 0;
    vector<int> firstSeen(n, -1);  // for each remainder, the shortest prefix with it
    firstSeen[0] = 0;
    for (int i = 1; i <= n; i++) {
        rem = ((rem + a[i - 1]) % n + n) % n;
        if (firstSeen[rem] != -1) return {firstSeen[rem], i};
        firstSeen[rem] = i;
    }
    return {-1, -1};  // not reached: n+1 prefixes, n remainders
}
