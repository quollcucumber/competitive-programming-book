#pragma once
#include <bits/stdc++.h>
using namespace std;

// Smallest start of a lexicographically minimal rotation. O(n). Returns 0 for n = 0.
int minimalRotation(const string& s) {
    int n = s.size(), i = 0, j = 1, k = 0;     // i and j are candidates, k letters agree
    auto at = [&](int x) { return s[x < n ? x : x - n]; };
    while (i < n && j < n && k < n) {
        if (at(i + k) == at(j + k)) { k++; continue; }
        if (at(i + k) > at(j + k)) i += k + 1; // starts i .. i+k all lose
        else j += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}
