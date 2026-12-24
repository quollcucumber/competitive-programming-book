#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "simplex/simplex.hpp"

// Row player picks row i, column player picks column j, the column player pays pay[i][j].
// Returns the value of the game and the best probabilities for the row player.
pair<long double, vector<long double>> solveGame(vector<vector<long double>> pay) {
    using ld = long double;
    int rows = pay.size(), cols = pay[0].size();
    ld shift = 1e18;
    for (auto& row : pay) for (ld v : row) shift = min(shift, v);
    for (auto& row : pay) for (ld& v : row) v += 1 - shift;     // now every entry is >= 1
    // Maximise q_0 + ... + q_{cols-1} with pay * q <= 1, q >= 0.
    Simplex lp(pay, vector<ld>(rows, 1), vector<ld>(cols, 1));
    lp.solve();
    ld value = 1 / lp.value;
    vector<ld> p(rows);
    for (int i = 0; i < rows; i++) p[i] = lp.y[i] * value;      // the dual, scaled to sum 1
    return {value - (1 - shift), p};
}
