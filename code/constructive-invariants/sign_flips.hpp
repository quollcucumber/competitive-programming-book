#pragma once
#include <bits/stdc++.h>
using namespace std;

// Flips signs of whole rows and columns until no row or column sum is negative.
// Changes the nonempty matrix m in place and returns the number of flips.
int makeSumsNonNegative(vector<vector<long long>>& m) {
    int R = m.size(), C = m[0].size(), flips = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int r = 0; r < R; r++) {
            long long s = 0;
            for (int c = 0; c < C; c++) s += m[r][c];
            if (s >= 0) continue;
            for (int c = 0; c < C; c++) m[r][c] = -m[r][c];
            flips++, changed = true;
        }
        for (int c = 0; c < C; c++) {
            long long s = 0;
            for (int r = 0; r < R; r++) s += m[r][c];
            if (s >= 0) continue;
            for (int r = 0; r < R; r++) m[r][c] = -m[r][c];
            flips++, changed = true;
        }
    }
    return flips;
}
