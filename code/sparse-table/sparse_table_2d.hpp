#pragma once
#include <bits/stdc++.h>
using namespace std;

// Minimum over rectangles of a fixed n x m grid, n, m >= 1.
struct SparseTable2D {
    int n, m;
    // t[p][q][i * m + j] = minimum of the 2^p x 2^q rectangle with top left cell (i, j)
    vector<vector<vector<int>>> t;

    static int lg(int x) { return 31 - __builtin_clz(x); }

    explicit SparseTable2D(const vector<vector<int>>& a) : n(a.size()), m(a[0].size()) {
        t.assign(lg(n) + 1, vector<vector<int>>(lg(m) + 1, vector<int>(n * m)));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) t[0][0][i * m + j] = a[i][j];
        for (int p = 0; (1 << p) <= n; p++) {
            for (int q = 0; (1 << q) <= m; q++) {
                if (p == 0 && q == 0) continue;
                // split across the rows if possible, otherwise across the columns
                const vector<int>& half = p > 0 ? t[p - 1][q] : t[p][q - 1];
                int shift = p > 0 ? (1 << (p - 1)) * m : 1 << (q - 1);
                for (int i = 0; i + (1 << p) <= n; i++)
                    for (int j = 0; j + (1 << q) <= m; j++) {
                        int c = i * m + j;
                        t[p][q][c] = min(half[c], half[c + shift]);
                    }
            }
        }
    }
    int query(int r1, int c1, int r2, int c2) const {  // rows r1..r2-1, columns c1..c2-1
        int p = lg(r2 - r1), q = lg(c2 - c1);
        const vector<int>& s = t[p][q];
        int r = r2 - (1 << p), c = c2 - (1 << q);
        return min({s[r1 * m + c1], s[r1 * m + c], s[r * m + c1], s[r * m + c]});
    }
};
