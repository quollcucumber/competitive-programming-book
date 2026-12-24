#pragma once
#include <bits/stdc++.h>
using namespace std;

// Tiles an R x C board (R even, C >= 2) with two holes of different colours.
// Returns a grid with -1 in the holes and equal numbers in the cells of one domino.
vector<vector<int>> tileWithHoles(int R, int C, pair<int, int> h1, pair<int, int> h2) {
    vector<pair<int, int>> cycle;
    for (int r = R - 1; r >= 0; r--) cycle.push_back({r, 0});
    for (int r = 0; r < R; r++)
        for (int c = 1; c < C; c++) cycle.push_back({r, r % 2 == 0 ? c : C - c});
    int L = cycle.size(), used = 0;
    int start = find(cycle.begin(), cycle.end(), h1) - cycle.begin();
    vector<vector<int>> id(R, vector<int>(C, -1));
    for (int t = 1; t < L; t++) {
        auto [r, c] = cycle[(start + t) % L];
        if (make_pair(r, c) == h2) continue;
        t++;  // the next cell on the cycle is free: pair the two
        auto [r2, c2] = cycle[(start + t) % L];
        id[r][c] = id[r2][c2] = used++;
    }
    return id;
}
