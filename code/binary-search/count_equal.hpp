#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "binary-search/first_true.hpp"

// a is sorted in increasing order. How many elements equal x?
int countEqual(const vector<int>& a, int x) {
    int n = a.size();
    int from = firstTrue(-1, n, [&](int i) { return a[i] >= x; });
    int to = firstTrue(-1, n, [&](int i) { return a[i] > x; });
    return to - from;                          // equal elements fill [from, to)
}
