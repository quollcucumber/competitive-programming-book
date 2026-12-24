#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-primitives/point.hpp"

// a, b: strictly convex, counterclockwise, not empty (1 or 2 points are fine).
// All sums p + q with p in a, q in b, as a strictly convex polygon.
vector<P> minkowskiSum(vector<P> a, vector<P> b) {
    auto lower = [](P p, P q) { return p.y != q.y ? p.y < q.y : p.x < q.x; };
    rotate(a.begin(), min_element(a.begin(), a.end(), lower), a.end());
    rotate(b.begin(), min_element(b.begin(), b.end(), lower), b.end());
    int n = a.size(), m = b.size(), i = 0, j = 0;
    vector<P> res;
    while (i < n || j < m) {
        res.push_back(a[i % n] + b[j % m]);
        ll s;  // > 0: a's next edge comes first, < 0: b's does, 0: same direction
        if (i == n) s = -1;
        else if (j == m) s = 1;
        else s = (a[(i + 1) % n] - a[i]).cross(b[(j + 1) % m] - b[j]);
        if (s >= 0) i++;
        if (s <= 0) j++;
    }
    return res;
}
