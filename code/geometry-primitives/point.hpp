#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

template <class T>
struct Point {
    T x, y;
    Point operator+(Point o) const { return {x + o.x, y + o.y}; }
    Point operator-(Point o) const { return {x - o.x, y - o.y}; }
    Point operator*(T k) const { return {x * k, y * k}; }
    bool operator==(Point o) const { return x == o.x && y == o.y; }
    bool operator<(Point o) const { return x != o.x ? x < o.x : y < o.y; }  // by x, then y
    T dot(Point o) const { return x * o.x + y * o.y; }
    T cross(Point o) const { return x * o.y - y * o.x; }
    T norm2() const { return x * x + y * y; }  // squared length
};
using P = Point<ll>;      // exact, for integer input
using D = Point<double>;  // for results that need not be integers

double length(P v) { return sqrt((double)v.norm2()); }
double length(D v) { return sqrt(v.norm2()); }
D toD(P p) { return {(double)p.x, (double)p.y}; }

int sgn(ll v) { return (v > 0) - (v < 0); }

// > 0: a, b, c turn left.  < 0: they turn right.  0: all on one line.
// Exact when every |coordinate| <= 1e9.
ll cross(P a, P b, P c) { return (b - a).cross(c - a); }
