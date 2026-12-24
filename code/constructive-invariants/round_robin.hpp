#pragma once
#include <bits/stdc++.h>
using namespace std;

// Schedule for n players 0..n-1, n even: n-1 rounds of n/2 matches each,
// and every pair of players meets exactly once.
vector<vector<pair<int, int>>> roundRobin(int n) {
    int m = n - 1;
    vector<vector<pair<int, int>>> rounds(m);
    for (int r = 0; r < m; r++)
        for (int i = 0; i < m; i++) {
            int j = (r - i + m) % m;
            if (i == j) rounds[r].push_back({i, n - 1});
            else if (i < j) rounds[r].push_back({i, j});
        }
    return rounds;
}
