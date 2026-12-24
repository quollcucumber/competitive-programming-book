#pragma once
#include <bits/stdc++.h>
using namespace std;

// reach[i][j] = 1 if there is an edge i -> j. Afterwards reach[i][j] = 1 if there is a
// path from i to j with at least one edge. N is the maximum number of vertices.
template <size_t N>
void transitiveClosure(vector<bitset<N>>& reach) {
    int n = reach.size();
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            if (reach[i][k]) reach[i] |= reach[k];
}
