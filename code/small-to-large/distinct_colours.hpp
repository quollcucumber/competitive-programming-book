#pragma once
#include <bits/stdc++.h>
using namespace std;

// result[v] = number of different colours in the subtree of v (root 0).
struct SubtreeColours {
    const vector<vector<int>>& adj;
    const vector<int>& colour;
    vector<int> result;
    SubtreeColours(const vector<vector<int>>& g, const vector<int>& c)
        : adj(g), colour(c), result(g.size()) { solve(0, -1); }
    set<int> solve(int v, int parent) {
        set<int> mine{colour[v]};
        for (int c : adj[v]) if (c != parent) {
            set<int> other = solve(c, v);
            if (other.size() > mine.size()) swap(mine, other);  // O(1), moves no elements
            for (int x : other) mine.insert(x);                 // the smaller set is copied
        }
        result[v] = mine.size();
        return mine;  // moved, not copied
    }
};
