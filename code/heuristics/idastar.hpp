#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sliding puzzle on a W x W board, W >= 2. b lists the cells row by row, 0 is the gap.
// The solved board is 1, 2, ..., W*W-1, 0. It must be reachable from b.
struct SlidingPuzzle {
    int W, limit, nextLimit;
    vector<int> b;
    string path;  // moves of the gap: L, R, U, D

    int home(int tile, int cell) const {  // steps from cell to the tile's final cell
        return abs((tile - 1) / W - cell / W) + abs((tile - 1) % W - cell % W);
    }
    // used: moves made, h: sum of home() over all tiles, back: the move that would undo
    bool dfs(int gap, int used, int h, int back) {
        if (used + h > limit) { nextLimit = min(nextLimit, used + h); return false; }
        if (h == 0) return true;
        const int dr[] = {0, 0, -1, 1}, dc[] = {-1, 1, 0, 0};
        for (int k = 0; k < 4; k++) {
            int r = gap / W + dr[k], c = gap % W + dc[k];
            if (k == back || r < 0 || r >= W || c < 0 || c >= W) continue;
            int from = r * W + c, tile = b[from];
            swap(b[gap], b[from]);
            path += "LRUD"[k];
            int newH = h - home(tile, from) + home(tile, gap);
            if (dfs(from, used + 1, newH, k ^ 1)) return true;
            path.pop_back();
            swap(b[gap], b[from]);
        }
        return false;
    }
    string solve(int width, vector<int> board) {
        W = width, b = board, path = "";
        int gap = find(b.begin(), b.end(), 0) - b.begin(), h = 0;
        for (int i = 0; i < W * W; i++) if (b[i]) h += home(b[i], i);
        for (limit = h;; limit = nextLimit) {
            nextLimit = INT_MAX;
            if (dfs(gap, 0, h, -1)) return path;
        }
    }
};
