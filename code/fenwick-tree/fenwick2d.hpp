#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Fenwick2D {
    int h, w;
    vector<vector<long long>> t;
    Fenwick2D(int h, int w) : h(h), w(w), t(h + 1, vector<long long>(w + 1, 0)) {}
    void add(int row, int col, long long delta) {  // 0-based cell
        for (int i = row + 1; i <= h; i += i & -i)
            for (int j = col + 1; j <= w; j += j & -j) t[i][j] += delta;
    }
    long long prefix(int rows, int cols) const {  // first `rows` rows, `cols` columns
        long long s = 0;
        for (int i = rows; i > 0; i -= i & -i)
            for (int j = cols; j > 0; j -= j & -j) s += t[i][j];
        return s;
    }
    // Rows r1 <= row < r2 and columns c1 <= col < c2.
    long long sum(int r1, int c1, int r2, int c2) const {
        return prefix(r2, c2) - prefix(r1, c2) - prefix(r2, c1) + prefix(r1, c1);
    }
};
