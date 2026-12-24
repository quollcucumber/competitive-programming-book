#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of ways to pick one element from each array so that the four add up to S.
// Time O(n^2 log n) and memory O(n^2) if every array has n elements.
long long countFour(const vector<long long>& A, const vector<long long>& B,
                    const vector<long long>& C, const vector<long long>& D, long long S) {
    vector<long long> ab, cd;
    for (long long a : A) for (long long b : B) ab.push_back(a + b);
    for (long long c : C) for (long long d : D) cd.push_back(c + d);
    sort(ab.begin(), ab.end());
    sort(cd.rbegin(), cd.rend());  // decreasing: the partners S - x of increasing x
    long long total = 0;
    size_t i = 0, j = 0;
    while (i < ab.size() && j < cd.size()) {
        if (ab[i] + cd[j] < S) i++;
        else if (ab[i] + cd[j] > S) j++;
        else {
            long long x = ab[i], y = cd[j], cx = 0, cy = 0;
            while (i < ab.size() && ab[i] == x) i++, cx++;
            while (j < cd.size() && cd[j] == y) j++, cy++;
            total += cx * cy;      // every x with every y
        }
    }
    return total;
}
