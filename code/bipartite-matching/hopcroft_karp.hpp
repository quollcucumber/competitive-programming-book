#pragma once
#include <bits/stdc++.h>
using namespace std;

struct HopcroftKarp {
    vector<vector<int>> adj;                  // adj[a] = right neighbours of left a
    vector<int> matchL, matchR;               // partners, or -1
    vector<int> level, nextEdge;              // for left vertices only
    HopcroftKarp(int L, int R)
        : adj(L), matchL(L, -1), matchR(R, -1), level(L), nextEdge(L) {}
    void addEdge(int a, int b) { adj[a].push_back(b); }

    bool buildLevels() {
        vector<int> queue;
        for (int a = 0; a < (int)adj.size(); a++) {
            level[a] = matchL[a] == -1 ? 0 : -1;
            if (level[a] == 0) queue.push_back(a);
        }
        bool freeRight = false;
        for (size_t i = 0; i < queue.size(); i++)
            for (int b : adj[queue[i]]) {
                int next = matchR[b];         // the only way on from b
                if (next == -1) freeRight = true;
                else if (level[next] == -1) {
                    level[next] = level[queue[i]] + 1;
                    queue.push_back(next);
                }
            }
        return freeRight;
    }
    bool augment(int a) {
        for (int& i = nextEdge[a]; i < (int)adj[a].size(); i++) {
            int b = adj[a][i], next = matchR[b];
            if (next == -1 || (level[next] == level[a] + 1 && augment(next))) {
                matchL[a] = b;
                matchR[b] = a;
                return true;
            }
        }
        return false;
    }
    int solve() {
        int size = 0;
        while (buildLevels()) {
            fill(nextEdge.begin(), nextEdge.end(), 0);
            for (int a = 0; a < (int)adj.size(); a++)
                if (matchL[a] == -1 && augment(a)) size++;
        }
        return size;
    }
};
