#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of pairs of positions i < j with a[i] == a[j]. O(n^2) steps.
long long equalPairsSlow(const vector<int>& a) {
    long long pairs = 0;
    for (size_t j = 0; j < a.size(); j++)
        for (size_t i = 0; i < j; i++)
            if (a[i] == a[j]) pairs++;
    return pairs;
}

// The same number in O(n log n). The vector is copied, so the caller keeps the original.
long long equalPairsFast(vector<int> a) {
    sort(a.begin(), a.end());
    long long pairs = 0, run = 0;  // run = earlier copies of the current value
    for (size_t j = 0; j < a.size(); j++) {
        run = (j > 0 && a[j] == a[j - 1]) ? run + 1 : 0;
        pairs += run;
    }
    return pairs;
}
