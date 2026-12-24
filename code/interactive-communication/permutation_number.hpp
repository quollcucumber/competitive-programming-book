#pragma once
#include <bits/stdc++.h>
using namespace std;

// A bijection between permutations of 0..n-1 and the numbers 0..n!-1, for n <= 20.
unsigned long long permutationToNumber(const vector<int>& p) {
    int n = p.size();
    unsigned long long code = 0;
    for (int i = 0; i < n; i++) {
        int smaller = 0;                       // unused values below p[i]: 0..n-1-i of them
        for (int j = i + 1; j < n; j++) smaller += p[j] < p[i];
        code = code * (n - i) + smaller;
    }
    return code;
}
vector<int> numberToPermutation(unsigned long long code, int n) {
    vector<int> p(n);
    for (int i = n - 1; i >= 0; i--) {
        p[i] = code % (n - i);
        code /= n - i;
        for (int j = i + 1; j < n; j++) p[j] += p[j] >= p[i];     // make room for p[i]
    }
    return p;
}
