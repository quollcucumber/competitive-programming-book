#pragma once
#include <bits/stdc++.h>
using namespace std;

// The same count. Bit c of a mask stands for column c in the current row. Needs n <= 30.
// Call countQueens((1 << n) - 1, 0, 0, 0).
long long countQueens(int all, int columns, int toLeft, int toRight) {
    if (columns == all) return 1;
    long long solutions = 0;
    for (int free = all & ~(columns | toLeft | toRight); free > 0; free &= free - 1) {
        int queen = free & -free;
        solutions += countQueens(all, columns | queen, (toLeft | queen) << 1 & all,
                                 (toRight | queen) >> 1);
    }
    return solutions;
}
