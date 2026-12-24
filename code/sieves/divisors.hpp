#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "sieves/trial_division.hpp"

// All divisors of the number with this factorisation, in no particular order.
vector<long long> divisorsFrom(const vector<pair<long long, int>>& factors) {
    vector<long long> divs = {1};
    for (auto [p, e] : factors) {
        int have = divs.size();              // divisors that do not use p
        long long power = 1;
        for (int k = 1; k <= e; k++) {
            power *= p;
            for (int i = 0; i < have; i++) divs.push_back(divs[i] * power);
        }
    }
    return divs;
}

// lists[x] = divisors of x in increasing order, for 1 <= x <= n. About n ln n numbers.
vector<vector<int>> divisorLists(int n) {
    vector<vector<int>> lists(n + 1);
    for (int d = 1; d <= n; d++)
        for (long long x = d; x <= n; x += d) lists[x].push_back(d);
    return lists;
}
