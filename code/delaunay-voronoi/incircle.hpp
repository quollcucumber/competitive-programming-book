#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128;

struct Pt { ll x, y; };
Pt operator-(Pt a, Pt b) { return {a.x - b.x, a.y - b.y}; }
ll cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
ll area2(Pt a, Pt b, Pt c) { return cross(b - a, c - a); }     // > 0: anticlockwise
ll dist2(Pt a, Pt b) { return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y); }

// Is d strictly inside the circle through a, b, c? Needs a, b, c anticlockwise.
// Exact for coordinates up to 1e9 in size.
bool inCircle(Pt a, Pt b, Pt c, Pt d) {
    a = a - d, b = b - d, c = c - d;
    Pt o{0, 0};
    return (i128)cross(b, c) * dist2(a, o) + (i128)cross(c, a) * dist2(b, o)
         + (i128)cross(a, b) * dist2(c, o) > 0;
}
