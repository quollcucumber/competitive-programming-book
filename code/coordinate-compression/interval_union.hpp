#pragma once
#include <bits/stdc++.h>
using namespace std;

// Merges intervals [l, r) with l < r into disjoint pieces, from left to right.
// Intervals that only touch, such as [1, 3) and [3, 5), are joined.
vector<pair<long long, long long>> intervalUnion(vector<pair<long long, long long>> v) {
    sort(v.begin(), v.end());                  // by left end
    vector<pair<long long, long long>> pieces;
    for (auto [l, r] : v) {
        if (pieces.empty() || l > pieces.back().second) pieces.push_back({l, r});
        else pieces.back().second = max(pieces.back().second, r);
    }
    return pieces;
}

long long unionLength(const vector<pair<long long, long long>>& v) {
    long long total = 0;
    for (auto [l, r] : intervalUnion(v)) total += r - l;
    return total;
}
