#pragma once
#include <bits/stdc++.h>
using namespace std;

// '#' is a wall. Returns the number of steps from the nearest source cell to every
// cell, moving up, down, left and right. -1 for walls and unreachable cells.
vector<vector<int>> gridDistances(const vector<string>& grid,
                                  const vector<pair<int, int>>& sources) {
    int rows = grid.size(), cols = rows ? grid[0].size() : 0;
    const int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    queue<pair<int, int>> q;
    for (auto [r, c] : sources)
        if (dist[r][c] == -1) {
            dist[r][c] = 0;
            q.push({r, c});
        }
    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols) continue;  // off the grid
            if (grid[nr][nc] == '#' || dist[nr][nc] != -1) continue;
            dist[nr][nc] = dist[r][c] + 1;
            q.push({nr, nc});
        }
    }
    return dist;
}
