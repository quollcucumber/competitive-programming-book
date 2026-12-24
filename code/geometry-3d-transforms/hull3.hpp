#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-3d-transforms/vec3.hpp"

struct Face { int a, b, c; };                   // anticlockwise seen from outside

// Triangles of the convex hull, as indices into p. Several triangles can lie in one
// plane. Returns {} if all points are in one plane. O(n^2), coordinates up to 1e9.
vector<Face> hull3(const vector<I3>& p) {
    int n = p.size(), b = 0, c = 0, d = 0;
    auto area0 = [&](int i) {
        I3 v = (p[b] - p[0]).cross(p[i] - p[0]);
        return !v.x && !v.y && !v.z;
    };
    while (b < n && !(p[b] - p[0]).x && !(p[b] - p[0]).y && !(p[b] - p[0]).z) b++;
    while (b < n && c < n && area0(c)) c++;
    while (b < n && c < n && d < n && volume6(p[0], p[b], p[c], p[d]) == 0) d++;
    if (b >= n || c >= n || d >= n) return {};

    vector<Face> hull{{0, b, c}, {0, c, b}};    // a flat hull with two sides
    vector<vector<bool>> seen(n, vector<bool>(n));
    auto add = [&](int i) {
        vector<Face> keep;
        vector<pair<int, int>> sides;           // directed sides of the visible faces
        for (Face f : hull) {
            if (volume6(p[f.a], p[f.b], p[f.c], p[i]) <= 0) keep.push_back(f);
            else for (auto s : {pair(f.a, f.b), pair(f.b, f.c), pair(f.c, f.a)})
                sides.push_back(s), seen[s.first][s.second] = true;
        }
        for (auto [u, v] : sides)               // the other side is not visible: horizon
            if (!seen[v][u]) keep.push_back({u, v, i});
        for (auto [u, v] : sides) seen[u][v] = false;
        hull = keep;
    };
    add(d);
    for (int i = 0; i < n; i++) add(i);
    return hull;
}
ld surfaceArea(const vector<I3>& p, const vector<Face>& hull) {
    ld s = 0;
    for (Face f : hull) s += (p[f.b] - p[f.a]).cross(p[f.c] - p[f.a]).len() / 2;
    return s;
}
ld volume(const vector<I3>& p, const vector<Face>& hull) {
    i128 s = 0;
    for (Face f : hull) s -= volume6(p[f.a], p[f.b], p[f.c], p[0]);
    return (ld)s / 6;
}
