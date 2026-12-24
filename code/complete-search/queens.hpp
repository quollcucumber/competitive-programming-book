#pragma once
#include <bits/stdc++.h>
using namespace std;

// Counts the ways to place n queens on an n x n board so that no two attack each other.
struct Queens {
    int n;
    vector<bool> column, down, up;  // is this line already used?
    vector<int> queenAt;            // queenAt[r] = column of the queen in row r
    long long solutions = 0;

    explicit Queens(int size)
        : n(size), column(n), down(2 * n), up(2 * n), queenAt(n) {}

    void place(int r) {  // rows 0..r-1 are filled
        if (r == n) { solutions++; return; }
        for (int c = 0; c < n; c++) {
            if (column[c] || down[r - c + n] || up[r + c]) continue;
            column[c] = down[r - c + n] = up[r + c] = true;
            queenAt[r] = c;
            place(r + 1);
            column[c] = down[r - c + n] = up[r + c] = false;
        }
    }
};
