#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "monotonic-stack-queue/histogram.hpp"

// Largest all-'.' rectangle (number of cells) in a grid of '.' and '#'.
long long largestEmptyRectangle(const vector<string>& grid) {
    if (grid.empty()) return 0;
    vector<long long> h(grid[0].size(), 0);
    long long best = 0;
    for (const string& row : grid) {
        for (size_t c = 0; c < h.size(); c++)
            h[c] = row[c] == '.' ? h[c] + 1 : 0;  // free cells ending in this row
        best = max(best, largestRectangle(h));
    }
    return best;
}
