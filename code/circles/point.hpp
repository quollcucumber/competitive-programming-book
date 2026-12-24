#pragma once
#include <bits/stdc++.h>
using namespace std;

using ld = long double;
const ld EPS = 1e-9L, PI = acosl(-1.0L);

struct P {
    ld x = 0, y = 0;
    P operator+(P o) const { return {x + o.x, y + o.y}; }
    P operator-(P o) const { return {x - o.x, y - o.y}; }
    P operator*(ld k) const { return {x * k, y * k}; }
    P operator/(ld k) const { return {x / k, y / k}; }
};
ld dot(P a, P b) { return a.x * b.x + a.y * b.y; }
ld cross(P a, P b) { return a.x * b.y - a.y * b.x; }
ld len2(P a) { return dot(a, a); }
ld len(P a) { return sqrtl(len2(a)); }
P turnLeft(P a) { return {-a.y, a.x}; }  // a rotated by +90 degrees

struct Circle { P c; ld r = 0; };
