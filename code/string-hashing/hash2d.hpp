#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "string-hashing/mod61.hpp"

const ull ROW_BASE = randomBase(), COL_BASE = randomBase();

struct GridHash {
    vector<vector<ull>> pre;        // pre[i][j] = hash of rows [0,i), columns [0,j)
    vector<ull> powR, powC;
    GridHash(const vector<string>& g) {      // needs at least one row
        int n = g.size(), m = g[0].size();
        pre.assign(n + 1, vector<ull>(m + 1, 0));
        powR.assign(n + 1, 1);
        powC.assign(m + 1, 1);
        for (int i = 0; i < n; i++) powR[i + 1] = mulMod(powR[i], ROW_BASE);
        for (int j = 0; j < m; j++) powC[j + 1] = mulMod(powC[j], COL_BASE);
        for (int i = 0; i < n; i++) {
            ull row = 0;            // 1D hash of g[i][0..j]
            for (int j = 0; j < m; j++) {
                row = addMod(mulMod(row, COL_BASE), (unsigned char)g[i][j] + 1);
                pre[i + 1][j + 1] = addMod(mulMod(pre[i][j + 1], ROW_BASE), row);
            }
        }
    }
    // Hash of rows [r1, r2) and columns [c1, c2).
    ull get(int r1, int c1, int r2, int c2) const {
        ull pr = powR[r2 - r1], pc = powC[c2 - c1];
        ull right = subMod(pre[r2][c2], mulMod(pre[r1][c2], pr));   // remove rows above
        ull left = subMod(pre[r2][c1], mulMod(pre[r1][c1], pr));    // same, columns < c1
        return subMod(right, mulMod(left, pc));
    }
};
