#pragma once
#include <bits/stdc++.h>
using namespace std;

// next[v] lists the positions reachable from v in one move. The graph must have no cycle.
// win[v] is 1 when the player who is about to move from v wins, 0 when they lose.
vector<char> solveAcyclicGame(const vector<vector<int>>& next) {
    int n = next.size();
    vector<char> win(n, -1);  // -1: not worked out yet
    auto solve = [&](auto&& self, int v) -> bool {
        if (win[v] != -1) return win[v];
        bool canWin = false;
        for (int u : next[v])
            if (!self(self, u)) { canWin = true; break; }  // hand the opponent a lost game
        win[v] = canWin;
        return canWin;
    };
    for (int v = 0; v < n; v++) solve(solve, v);
    return win;
}
