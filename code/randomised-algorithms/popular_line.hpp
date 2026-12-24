#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "randomised-algorithms/shuffle.hpp"

// Coordinates up to 1e9 in absolute value, n >= 2 different points. Returns the largest
// number of points on a line among `trials` lines through two random points.
int popularLine(const vector<pair<long long, long long>>& p, int trials) {
    int n = p.size(), best = 0;
    while (trials--) {
        int i = randomInt(0, n - 1), j = randomInt(0, n - 2);
        if (j >= i) j++;  // now (i, j) is a uniformly random pair with i != j
        long long dx = p[j].first - p[i].first, dy = p[j].second - p[i].second;
        int on = 0;
        for (auto [x, y] : p)
            on += (__int128)dx * (y - p[i].second) == (__int128)dy * (x - p[i].first);
        best = max(best, on);
    }
    return best;
}
