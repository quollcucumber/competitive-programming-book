#pragma once
#include <bits/stdc++.h>
using namespace std;

enum Outcome : char { DRAW, WIN, LOSE };  // for the player about to move

struct GameResult {
    vector<Outcome> outcome;
    vector<int> length;  // moves until the end under best play, -1 for a draw
};

// next[v]: moves from v. Cycles are allowed. A player who cannot move loses.
GameResult solveCyclicGame(const vector<vector<int>>& next) {
    int n = next.size();
    vector<vector<int>> prev(n);
    vector<int> left(n);  // successors of v not yet known to be WIN for the opponent
    GameResult res{vector<Outcome>(n, DRAW), vector<int>(n, -1)};
    queue<int> q;
    auto label = [&](int v, Outcome o, int len) {
        res.outcome[v] = o;
        res.length[v] = len;
        q.push(v);
    };
    for (int v = 0; v < n; v++) {
        left[v] = next[v].size();
        for (int u : next[v]) prev[u].push_back(v);
        if (left[v] == 0) label(v, LOSE, 0);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : prev[u]) {
            if (res.outcome[v] != DRAW) continue;  // already labelled
            if (res.outcome[u] == LOSE) label(v, WIN, res.length[u] + 1);
            else if (--left[v] == 0) label(v, LOSE, res.length[u] + 1);
        }
    }
    return res;  // whatever was never labelled is a draw
}
