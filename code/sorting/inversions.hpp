#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sorts a[l..r) and returns its number of inversions: i < j with a[i] > a[j].
// Call sortAndCount(a, tmp, 0, a.size()), with tmp as large as a.
long long sortAndCount(vector<int>& a, vector<int>& tmp, int l, int r) {
    if (r - l <= 1) return 0;
    int m = (l + r) / 2;
    long long inv = sortAndCount(a, tmp, l, m) + sortAndCount(a, tmp, m, r);
    int i = l, j = m;
    for (int k = l; k < r; k++) {
        if (i == m || (j < r && a[j] < a[i])) {
            inv += m - i;                     // a[i..m) are all bigger than a[j]
            tmp[k] = a[j++];
        } else {
            tmp[k] = a[i++];
        }
    }
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    return inv;
}
