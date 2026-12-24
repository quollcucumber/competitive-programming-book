#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max-flow/dinic.hpp"

// weight[r][c] >= 0. Largest total weight of cells with no two sharing a side.
long long bestIndependentCells(const vector<vector<long long>>& weight) {
    int R = weight.size(), C = R ? weight[0].size() : 0, s = R * C, t = s + 1;
    const long long INF = LLONG_MAX / 4;
    Dinic net(R * C + 2);
    long long total = 0;
    for (int r = 0; r < R; r++) for (int c = 0; c < C; c++) {
        int id = r * C + c;
        total += weight[r][c];
        if ((r + c) % 2 == 1) { net.addEdge(id, t, weight[r][c]); continue; }
        net.addEdge(s, id, weight[r][c]);
        const int dr[] = {1, -1, 0, 0}, dc[] = {0, 0, 1, -1};
        for (int k = 0; k < 4; k++) {
            int r2 = r + dr[k], c2 = c + dc[k];
            if (0 <= r2 && r2 < R && 0 <= c2 && c2 < C)
                net.addEdge(id, r2 * C + c2, INF);
        }
    }
    return total - net.maxFlow(s, t);
}
