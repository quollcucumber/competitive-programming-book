#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "geometry-3d-transforms/vec3.hpp"

// A plane is given by one of its points a and a normal n != 0.
ld planeDist(D3 p, D3 a, D3 n) { return fabsl(n.dot(p - a)) / n.len(); }
D3 footOnPlane(D3 p, D3 a, D3 n) { return p - n * (n.dot(p - a) / n.dot(n)); }

// Where the line p + t*u meets the plane. Needs n.dot(u) != 0 (not parallel).
D3 lineMeetsPlane(D3 p, D3 u, D3 a, D3 n) { return p + u * (n.dot(a - p) / n.dot(u)); }

// Distance between the lines p + s*u and q + t*v.
ld lineDist(D3 p, D3 u, D3 q, D3 v) {
    D3 n = u.cross(v), w = q - p;
    if (n.len() <= 1e-12L * u.len() * v.len()) return w.cross(u).len() / u.len();
    return fabsl(n.dot(w)) / n.len();
}
// Rotates p by angle t around the axis through 0 with direction k, |k| = 1,
// anticlockwise when k points at the viewer.
D3 rotate(D3 p, D3 k, ld t) {
    return p * cosl(t) + k.cross(p) * sinl(t) + k * (k.dot(p) * (1 - cosl(t)));
}
