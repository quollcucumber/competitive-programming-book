#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest total weight of a path. Weights may be negative; one vertex alone counts as 0.
struct BestPath {
    const vector<vector<pair<int, long long>>>& adj;  // (neighbour, edge weight)
    long long best = 0;
    // Best total of a path that starts at v and only goes down. Never below 0.
    long long down(int v, int parent) {
        long long longest = 0;
        for (auto [c, w] : adj[v]) if (c != parent) {
            long long arm = down(c, v) + w;
            best = max(best, longest + arm);  // v is the top; join two different arms
            longest = max(longest, arm);
        }
        return longest;
    }
};

long long bestPath(const vector<vector<pair<int, long long>>>& adj) {
    BestPath solver{adj};
    solver.down(0, -1);
    return solver.best;
}
