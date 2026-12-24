#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sorts a[l..r), that is positions l, l+1, ..., r-1. tmp needs the same size as a.
// Stable: equal elements keep their order. Call mergeSort(a, tmp, 0, a.size()).
template <class T>
void mergeSort(vector<T>& a, vector<T>& tmp, int l, int r) {
    if (r - l <= 1) return;                   // 0 or 1 elements: already sorted
    int m = (l + r) / 2;
    mergeSort(a, tmp, l, m);
    mergeSort(a, tmp, m, r);
    int i = l, j = m;                         // fronts of the two sorted halves
    for (int k = l; k < r; k++) {
        // take from the right half only if its front is strictly smaller
        if (i == m || (j < r && a[j] < a[i])) tmp[k] = a[j++];
        else tmp[k] = a[i++];
    }
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
}
