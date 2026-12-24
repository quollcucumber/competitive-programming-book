#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[v] = number of levels of the subtree of v with exactly one vertex (root 0).
struct LonelyLevels {
    const vector<vector<int>>& adj;
    vector<int> result;
    struct Levels {
        vector<int> cnt;  // stored backwards: cnt.back() is level 0, the top vertex
        int lonely = 0;
    };
    LonelyLevels(const vector<vector<int>>& g) : adj(g), result(g.size()) { solve(0, -1); }
    Levels solve(int v, int parent) {
        Levels mine;
        for (int c : adj[v]) if (c != parent) {
            Levels other = solve(c, v);
            if (other.cnt.size() > mine.cnt.size()) swap(mine, other);
            int a = mine.cnt.size(), b = other.cnt.size();
            for (int d = 1; d <= b; d++) {  // line the tops up; b steps, the shorter depth
                int& x = mine.cnt[a - d];
                mine.lonely -= x == 1;
                x += other.cnt[b - d];
                mine.lonely += x == 1;
            }
        }
        mine.cnt.push_back(1);  // v becomes level 0, everything else moves one level down
        mine.lonely++;
        result[v] = mine.lonely;
        return mine;
    }
};
