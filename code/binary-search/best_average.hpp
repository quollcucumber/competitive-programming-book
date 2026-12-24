#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest average of a subarray with at least k elements. Needs 1 <= k <= n.
double bestAverage(const vector<int>& a, int k) {
    int n = a.size();
    auto possible = [&](double x) {            // is some average >= x?
        vector<double> p(n + 1, 0);            // prefix sums of a[i] - x
        double smallest = 0;                   // min of p[0..r-k]
        for (int r = 1; r <= n; r++) {
            p[r] = p[r - 1] + (a[r - 1] - x);
            if (r < k) continue;
            smallest = min(smallest, p[r - k]);
            if (p[r] >= smallest) return true;
        }
        return false;
    };
    double lo = *min_element(a.begin(), a.end());       // certainly possible
    double hi = *max_element(a.begin(), a.end());       // no average is larger
    for (int step = 0; step < 60; step++) {
        double mid = (lo + hi) / 2;
        if (possible(mid)) lo = mid;
        else hi = mid;
    }
    return lo;
}
