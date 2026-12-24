#pragma once
#include <bits/stdc++.h>
using namespace std;

const int MAXV = 2048;  // more than the number of variables

// row[i] holds the coefficients of equation i in bits 0..n-1 and its right side in bit n.
// Fills x with one solution (free variables are 0). Returns the rank, or -1 if there is
// no solution. There are 2^(n - rank) solutions.
int solveGF2(vector<bitset<MAXV>> row, int n, bitset<MAXV>& x) {
    int rank = 0, rows = row.size();
    vector<int> pivotColumn;
    for (int c = 0; c < n && rank < rows; c++) {
        int p = rank;
        while (p < rows && !row[p][c]) p++;
        if (p == rows) continue;
        swap(row[p], row[rank]);
        for (int i = 0; i < rows; i++)
            if (i != rank && row[i][c]) row[i] ^= row[rank];  // 64 columns at a time
        pivotColumn.push_back(c);
        rank++;
    }
    for (int i = rank; i < rows; i++)
        if (row[i][n]) return -1;
    x.reset();
    for (int r = 0; r < rank; r++) x[pivotColumn[r]] = row[r][n];
    return rank;
}
