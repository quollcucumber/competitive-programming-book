#pragma once
#include <bits/stdc++.h>
using namespace std;

// p is a permutation of 0..n-1. Fewest swaps of any two positions that sort it.
int minSwapsToSort(const vector<int>& p) {
    int n = p.size(), cycles = 0;
    vector<char> seen(n, 0);
    for (int s = 0; s < n; s++) {
        if (seen[s]) continue;
        cycles++;
        for (int i = s; !seen[i]; i = p[i]) seen[i] = 1;   // walk round the cycle
    }
    return n - cycles;
}
