#pragma once
#include <bits/stdc++.h>
using namespace std;

// Most of the given points on one circle through (0, 0). The points are distinct, not
// (0, 0), coordinates up to 1e6 in size. O(n^2 log n), exact.
int mostOnCircle(const vector<pair<long long, long long>>& p) {
    int n = p.size(), best = min(n, 1);
    for (int i = 0; i < n; i++) {
        auto [ax, ay] = p[i];
        map<pair<long long, long long>, int> cnt;       // direction from image i
        for (int j = i + 1; j < n; j++) {
            auto [bx, by] = p[j];
            if (ax * by == ay * bx) continue;           // on a line with (0, 0)
            long long A = ax * ax + ay * ay, B = bx * bx + by * by;
            long long dx = bx * A - ax * B, dy = by * A - ay * B, g = gcd(dx, dy);
            if (dx < 0 || (dx == 0 && dy < 0)) g = -g;
            best = max(best, 1 + ++cnt[{dx / g, dy / g}]);
        }
    }
    return best;
}
