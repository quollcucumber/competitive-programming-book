#pragma once
#include <bits/stdc++.h>
using namespace std;

// p[i][j] = sum of the cells in the first i rows and first j columns.
struct Prefix2D {
    vector<vector<long long>> p;
    Prefix2D(const vector<vector<int>>& a, int rows, int cols)
        : p(rows + 1, vector<long long>(cols + 1, 0)) {
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                p[i + 1][j + 1] = a[i][j] + p[i][j + 1] + p[i + 1][j] - p[i][j];
    }
    // Rows r1..r2-1 and columns c1..c2-1 (half-open in both directions).
    long long sum(int r1, int c1, int r2, int c2) const {
        return p[r2][c2] - p[r1][c2] - p[r2][c1] + p[r1][c1];
    }
};
