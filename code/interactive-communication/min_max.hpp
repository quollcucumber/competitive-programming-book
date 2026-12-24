#pragma once
#include <bits/stdc++.h>
using namespace std;

// Finds positions of a smallest and a largest of n >= 1 hidden numbers.
// less(i, j) asks whether number i < number j. At most ceil(3n / 2) - 2 questions, n >= 2.
template <class Less>
pair<int, int> minAndMax(int n, Less less) {
    int mn = 0, mx = 0, i = 1;
    if (n % 2 == 0) {
        if (less(0, 1)) mx = 1; else mn = 1;
        i = 2;
    }
    for (; i + 1 < n; i += 2) {
        int small = i, large = i + 1;
        if (less(large, small)) swap(small, large);
        if (less(small, mn)) mn = small;    // the larger one cannot be the minimum
        if (less(mx, large)) mx = large;    // the smaller one cannot be the maximum
    }
    return {mn, mx};
}
