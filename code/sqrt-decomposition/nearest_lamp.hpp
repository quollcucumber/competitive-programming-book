#pragma once
#include <bits/stdc++.h>
using namespace std;

// An h by w grid. Lamps get added; query the step distance to the nearest lamp.
struct NearestLamp {
    int h, w, limit;
    vector<int> dist;                // correct for all lamps except the waiting ones
    vector<pair<int, int>> waiting;  // lamps added since the last rebuild
    vector<int> bfs;                 // cells with their final distance, nearest first
    NearestLamp(int h, int w)
        : h(h), w(w), limit(max(1, (int)sqrt(h * w))), dist(h * w, INT_MAX) {}
    void addLamp(int r, int c) {
        waiting.push_back({r, c});
        if ((int)waiting.size() == limit) rebuild();
    }
    void rebuild() {  // BFS from the new lamps, visiting only cells that improve
        bfs.clear();
        for (auto [r, c] : waiting)
            if (dist[r * w + c] != 0) { dist[r * w + c] = 0; bfs.push_back(r * w + c); }
        waiting.clear();
        for (int i = 0; i < (int)bfs.size(); i++) {
            int r = bfs[i] / w, c = bfs[i] % w, d = dist[bfs[i]] + 1;
            const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
            for (int k = 0; k < 4; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                if (nr < 0 || nc < 0 || nr >= h || nc >= w) continue;
                int to = nr * w + nc;
                if (dist[to] > d) { dist[to] = d; bfs.push_back(to); }
            }
        }
    }
    int query(int r, int c) const {  // INT_MAX if there are no lamps yet
        int best = dist[r * w + c];
        for (auto [lr, lc] : waiting) best = min(best, abs(lr - r) + abs(lc - c));
        return best;
    }
};
