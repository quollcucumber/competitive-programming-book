#pragma once
#include <bits/stdc++.h>
using namespace std;

// Ways to cover all free cells ('.') of the grid with dominoes, modulo mod.
// Needs at least one row; O(rows * m * 2^m) for m columns, so keep m the smaller side.
long long countDominoTilings(const vector<string>& grid, long long mod) {
    int rows = grid.size(), m = grid[0].size();
    auto isFree = [&](int i, int j) { return i < rows && j < m && grid[i][j] == '.'; };
    // Bit j of a profile is 1 if the next unprocessed cell of column j is already covered.
    vector<long long> f(1 << m, 0);
    f[0] = 1 % mod;
    for (int i = 0; i < rows; i++) for (int j = 0; j < m; j++) {
        vector<long long> g(1 << m, 0);
        for (int p = 0; p < 1 << m; p++) {
            if (f[p] == 0) continue;
            auto add = [&](int q) { g[q] = (g[q] + f[p]) % mod; };
            if (!isFree(i, j) || (p >> j & 1)) {
                add(p & ~(1 << j));                         // nothing to do in this cell
                continue;
            }
            if (isFree(i + 1, j)) add(p | 1 << j);          // vertical domino
            if (isFree(i, j + 1) && !(p >> (j + 1) & 1))
                add(p | 1 << (j + 1));                      // horizontal domino
        }
        swap(f, g);
    }
    return f[0];
}
