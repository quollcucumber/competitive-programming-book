#pragma once
#include <bits/stdc++.h>
using namespace std;

// Tiles a 2^k x 2^k board, except cell (hr, hc), with L-shaped tiles of 3 cells.
// The three cells of a tile get the same number 1, 2, 3, ...; the hole gets 0.
struct Tromino {
    vector<vector<int>> id;
    int used = 0;
    Tromino(int k, int hr, int hc) : id(1 << k, vector<int>(1 << k, 0)) {
        solve(0, 0, 1 << k, hr, hc);
    }
    // Square with top left corner (r, c); (hr, hc) is its cell that is already taken.
    void solve(int r, int c, int size, int hr, int hc) {
        if (size == 1) return;
        int half = size / 2, tile = ++used;
        for (int down = 0; down < 2; down++)
            for (int right = 0; right < 2; right++) {
                int r2 = r + down * half, c2 = c + right * half;  // corner of the quarter
                bool hasHole = (hr >= r + half) == down && (hc >= c + half) == right;
                if (hasHole) {
                    solve(r2, c2, half, hr, hc);
                } else {
                    // the cell of this quarter that touches the centre
                    int cr = r + half - 1 + down, cc = c + half - 1 + right;
                    id[cr][cc] = tile;
                    solve(r2, c2, half, cr, cc);
                }
            }
    }
};
