#pragma once
#include <bits/stdc++.h>
using namespace std;

// Ways to choose any number of free cells ('.') so that no two chosen cells touch,
// not even at a corner. Modulo mod. Needs at least one row. O(rows * m * 2^m).
long long countKings(const vector<string>& grid, long long mod) {
    int rows = grid.size(), m = grid[0].size();
    // Bit j is column j's latest processed cell; bit m is the cell up and to the left.
    vector<long long> f(2 << m, 0);
    f[0] = 1 % mod;
    for (int i = 0; i < rows; i++) for (int j = 0; j < m; j++) {
        vector<long long> g(2 << m, 0);
        for (int p = 0; p < 2 << m; p++) {
            if (f[p] == 0) continue;
            bool up = p >> j & 1;
            bool upLeft = j > 0 && (p >> m & 1);
            bool left = j > 0 && (p >> (j - 1) & 1);
            bool upRight = j + 1 < m && (p >> (j + 1) & 1);
            int q = p & ~(1 << j) & ~(1 << m);
            if (up) q |= 1 << m;                            // corner cell for column j + 1
            g[q] = (g[q] + f[p]) % mod;                     // leave (i, j) empty
            if (grid[i][j] == '.' && !up && !upLeft && !left && !upRight)
                g[q | 1 << j] = (g[q | 1 << j] + f[p]) % mod;
        }
        swap(f, g);
    }
    return accumulate(f.begin(), f.end(), 0LL) % mod;
}
