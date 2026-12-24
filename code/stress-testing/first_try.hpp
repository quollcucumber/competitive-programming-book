#pragma once
#include <bits/stdc++.h>
using namespace std;

// Needs at least two numbers. Finds the largest product of two of them (or tries to).
long long maxProductDraft(const vector<int>& a) {
    int first = *max_element(a.begin(), a.end());
    int second = 0;
    for (int x : a)
        if (x != first) second = max(second, x);
    return first * second;
}

long long maxProductBrute(const vector<int>& a) {
    long long best = LLONG_MIN;
    for (size_t j = 0; j < a.size(); j++)
        for (size_t i = 0; i < j; i++) best = max(best, 1LL * a[i] * a[j]);
    return best;
}
