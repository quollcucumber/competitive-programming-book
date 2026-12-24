#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long FAR = 1e18;  // "no path"; all real distances must be below this

struct AllPairs {
    int n;
    vector<vector<long long>> d;  // d[i][j] = distance, FAR = no path, -FAR = no minimum
    vector<vector<int>> mid;      // largest inner vertex of the path found, -1 if none

    // weight[i][j] = weight of the edge i -> j, or FAR.
    AllPairs(vector<vector<long long>> weight)
            : n(weight.size()), d(move(weight)), mid(n, vector<int>(n, -1)) {
        for (int i = 0; i < n; i++) d[i][i] = min(d[i][i], 0LL);
        for (int k = 0; k < n; k++)
            for (int i = 0; i < n; i++) {
                if (d[i][k] == FAR) continue;
                for (int j = 0; j < n; j++)
                    if (d[k][j] != FAR && d[i][k] + d[k][j] < d[i][j]) {
                        d[i][j] = max(-FAR, d[i][k] + d[k][j]);  // no overflow
                        mid[i][j] = k;
                    }
            }
        for (int k = 0; k < n; k++)
            if (d[k][k] < 0)  // k lies on a closed walk of negative length
                for (int i = 0; i < n; i++)
                    for (int j = 0; j < n; j++)
                        if (d[i][k] != FAR && d[k][j] != FAR) d[i][j] = -FAR;
    }
    // Appends the vertices after i on a shortest path from i to j, for i != j.
    // Only for graphs without negative cycles, and only if d[i][j] != FAR.
    void appendPath(int i, int j, vector<int>& path) const {
        if (mid[i][j] == -1) {
            path.push_back(j);
            return;
        }
        appendPath(i, mid[i][j], path);
        appendPath(mid[i][j], j, path);
    }
};
