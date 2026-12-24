#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest total on a path from the top left to the bottom right cell, moving
// only right or down. The grid is non-empty; entries may be negative.
long long bestGridPath(const vector<vector<int>>& a) {
    int cols = a[0].size();
    vector<long long> best(cols);
    for (int i = 0; i < (int)a.size(); i++)
        for (int j = 0; j < cols; j++) {
            // best[j] still belongs to row i-1, best[j-1] already belongs to row i
            if (i > 0 && j > 0) best[j] = max(best[j], best[j - 1]);
            else if (j > 0) best[j] = best[j - 1];  // top row: only from the left
            // left column: only from above, and best[j] holds that value already
            best[j] += a[i][j];
        }
    return best[cols - 1];
}

// The same, and also the moves of one best path, as a string of 'R' and 'D'.
pair<long long, string> bestGridMoves(const vector<vector<int>>& a) {
    int rows = a.size(), cols = a[0].size();
    vector<vector<long long>> best(rows, vector<long long>(cols));
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            long long before = (i == 0 && j == 0) ? 0 : LLONG_MIN;
            if (i > 0) before = max(before, best[i - 1][j]);
            if (j > 0) before = max(before, best[i][j - 1]);
            best[i][j] = before + a[i][j];
        }
    string moves;
    for (int i = rows - 1, j = cols - 1; i > 0 || j > 0;) {
        // came from above if that explains the value stored here
        if (i > 0 && best[i][j] == best[i - 1][j] + a[i][j]) { moves += 'D'; i--; }
        else { moves += 'R'; j--; }
    }
    reverse(moves.begin(), moves.end());
    return {best[rows - 1][cols - 1], moves};
}
