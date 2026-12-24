#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fewest steps between two free cells of a grid ('#' is a wall), or -1. Cells are
// numbered row * width + column. visited counts the cells taken from the queue.
int aStar(const vector<string>& g, int start, int goal, int& visited) {
    int h = g.size(), w = g[0].size();
    auto guess = [&](int c) { return abs(c / w - goal / w) + abs(c % w - goal % w); };
    vector<int> dist(h * w, INT_MAX);
    vector<char> closed(h * w, 0);
    // (dist + guess, guess, cell): among equal sums prefer cells near the goal
    priority_queue<array<int, 3>, vector<array<int, 3>>, greater<>> pq;
    dist[start] = visited = 0;
    pq.push({guess(start), guess(start), start});
    while (!pq.empty()) {
        int c = pq.top()[2];
        pq.pop();
        if (closed[c]) continue;
        closed[c] = 1, visited++;
        if (c == goal) return dist[c];
        const int dr[] = {0, 0, 1, -1}, dc[] = {1, -1, 0, 0};
        for (int k = 0; k < 4; k++) {
            int r = c / w + dr[k], q = c % w + dc[k];
            if (r < 0 || r >= h || q < 0 || q >= w || g[r][q] == '#') continue;
            int to = r * w + q;
            if (dist[c] + 1 < dist[to]) {
                dist[to] = dist[c] + 1;
                pq.push({dist[to] + guess(to), guess(to), to});
            }
        }
    }
    return -1;
}
