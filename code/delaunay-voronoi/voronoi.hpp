#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "delaunay-voronoi/delaunay.hpp"

using ld = long double;

pair<ld, ld> circumcentre(Pt a, Pt b, Pt c) {           // needs area2(a, b, c) != 0
    Pt u = b - a, v = c - a, o{0, 0};
    ld s = 2.0L * cross(u, v), uu = dist2(u, o), vv = dist2(v, o);
    return {a.x + (uu * v.y - vv * u.y) / s, a.y + (vv * u.x - uu * v.x) / s};
}

// Corners of the Voronoi cell of point i in anticlockwise order (repeated if four or
// more points share a circle), or {} if the cell is unbounded.
vector<pair<ld, ld>> voronoiCell(const Delaunay& d, int i) {
    vector<pair<ld, ld>> cell;
    int e = d.first[i];
    if (e < 0) return {};
    do {
        int f = d.nxt[e], v = d.to[e], w = d.to[f];
        if (area2(d.p[i], d.p[v], d.p[w]) <= 0) return {};      // i is on the hull
        cell.push_back(circumcentre(d.p[i], d.p[v], d.p[w]));
        e = f;
    } while (e != d.first[i]);
    return cell;
}
