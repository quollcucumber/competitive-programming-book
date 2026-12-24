#pragma once
#include <bits/stdc++.h>
using namespace std;

// up[j][v] is the vertex reached from v after 2^j steps. Needs 0 <= to[v] < n.
struct Jumper {
    vector<vector<int>> up;
    Jumper(const vector<int>& to, long long maxSteps) : up(1, to) {
        int n = to.size();
        for (int j = 1; (maxSteps >> j) > 0; j++) {
            up.push_back(vector<int>(n));
            for (int v = 0; v < n; v++) up[j][v] = up[j - 1][up[j - 1][v]];
        }
    }
    int jump(int v, long long steps) const {  // 0 <= steps <= maxSteps
        for (int j = 0; steps > 0; j++, steps >>= 1)
            if (steps & 1) v = up[j][v];
        return v;
    }
};
