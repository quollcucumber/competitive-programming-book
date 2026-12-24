#pragma once
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128;
using ld = long double;

template <class T> struct Vec3 {
    T x, y, z;
    Vec3 operator+(Vec3 o) const { return {x + o.x, y + o.y, z + o.z}; }
    Vec3 operator-(Vec3 o) const { return {x - o.x, y - o.y, z - o.z}; }
    Vec3 operator*(T k) const { return {x * k, y * k, z * k}; }
    Vec3 cross(Vec3 o) const {
        return {y * o.z - z * o.y, z * o.x - x * o.z, x * o.y - y * o.x};
    }
    ld dot(Vec3 o) const { return (ld)x * o.x + (ld)y * o.y + (ld)z * o.z; }
    ld len() const { return sqrtl(dot(*this)); }
};
using I3 = Vec3<ll>;
using D3 = Vec3<ld>;

// Six times the signed volume of the tetrahedron a, b, c, d. Positive if d is on the
// side from which a, b, c looks anticlockwise. Exact for coordinates up to 1e9 in size.
i128 volume6(I3 a, I3 b, I3 c, I3 d) {
    I3 n = (b - a).cross(c - a), v = d - a;
    return (i128)n.x * v.x + (i128)n.y * v.y + (i128)n.z * v.z;
}
