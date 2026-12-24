#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fewest moves from s to t, or -1. neighbours(u) returns all states one move away from u.
// Moves must be reversible: if v is a neighbour of u, then u is a neighbour of v.
template <class F>
int twoWayBfs(const string& s, const string& t, F neighbours) {
    if (s == t) return 0;
    unordered_set<string> seen[2] = {{s}, {t}};
    vector<string> last[2] = {{s}, {t}};     // the outermost completed level of each side
    int moves = 0;                           // completed levels of both sides together
    while (!last[0].empty() && !last[1].empty()) {
        int side = last[0].size() <= last[1].size() ? 0 : 1;  // grow the smaller one
        vector<string> next;
        moves++;
        for (const string& u : last[side])
            for (const string& v : neighbours(u)) {
                if (seen[1 - side].count(v)) return moves;
                if (seen[side].insert(v).second) next.push_back(v);
            }
        last[side].swap(next);
    }
    return -1;
}
