#pragma once
#include <bits/stdc++.h>
using namespace std;

using cd = complex<double>;

// In place. a.size() must be a power of two.
// Forward: a[k] becomes the sum of a[j] * w^(jk), w = e^(2 pi i / n).
// Inverse: undoes the forward transform, including the division by n.
void fft(vector<cd>& a, bool inverse = false) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {         // j is always i with its bits reversed
        int bit = n / 2;
        for (; j & bit; bit /= 2) j ^= bit;      // add 1 to j, carrying to the right
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int half = 1; half < n; half *= 2) {    // join blocks of size half in pairs
        vector<cd> root(half);
        for (int k = 0; k < half; k++) root[k] = polar(1.0, acos(-1.0) * k / half);
        for (int start = 0; start < n; start += 2 * half) {
            for (int k = start; k < start + half; k++) {
                cd u = a[k], v = a[k + half] * root[k - start];
                a[k] = u + v;
                a[k + half] = u - v;
            }
        }
    }
    if (inverse) {
        reverse(a.begin() + 1, a.end());         // the value at w^(-k) sits at n - k
        for (cd& x : a) x /= n;
    }
}
