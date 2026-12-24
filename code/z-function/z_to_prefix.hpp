#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "z-function/z_function.hpp"

// Turns the Z-array into the prefix function without looking at the string.
vector<int> prefixFromZ(const vector<int>& z) {
    int n = z.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++)
        for (int end = i + z[i] - 1; end >= i && pi[end] == 0; end--)
            pi[end] = end - i + 1;     // first start to reach end is the longest border
    return pi;
}
