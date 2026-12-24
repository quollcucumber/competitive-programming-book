#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many "add v to a rectangle" updates first, then the whole grid at once.
struct Difference2D {
    int rows, cols;
    vector<vector<long long>> d;
    Difference2D(int rows, int cols)
        : rows(rows), cols(cols), d(rows + 1, vector<long long>(cols + 1, 0)) {}
    // Rows r1..r2-1, columns c1..c2-1.
    void add(int r1, int c1, int r2, int c2, long long v) {
        d[r1][c1] += v;
        d[r1][c2] -= v;
        d[r2][c1] -= v;
        d[r2][c2] += v;
    }
    vector<vector<long long>> values() const {
        auto a = d;
        for (int i = 0; i <= rows; i++)        // running sums along each row
            for (int j = 1; j <= cols; j++) a[i][j] += a[i][j - 1];
        for (int i = 1; i <= rows; i++)        // then down each column
            for (int j = 0; j <= cols; j++) a[i][j] += a[i - 1][j];
        return a;                              // use only rows x cols; the rest is spare
    }
};
