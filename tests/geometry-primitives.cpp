#include "geometry-primitives/point.hpp"
#include "geometry-primitives/segments.hpp"
#include "geometry-primitives/line_intersection.hpp"
#include "geometry-primitives/distance.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
bool near(double a, double b, double e = 1e-6) { return fabs(a - b) <= e * max({1.0, fabs(a), fabs(b)}); }

// Independent exact check: solve for the parameters as fractions, or compare intervals if parallel.
bool bruteMeet(P a, P b, P c, P d) {
    P u = b - a, v = d - c, w = c - a;
    ll den = u.x * v.y - u.y * v.x;
    if (den != 0) {
        ll t = w.x * v.y - w.y * v.x, s = w.x * u.y - w.y * u.x;
        if (den < 0) den = -den, t = -t, s = -s;
        return 0 <= t && t <= den && 0 <= s && s <= den;
    }
    P dir = u == P{0, 0} ? v : u;
    if (dir == P{0, 0}) return a == c;
    if (dir.x * w.y != dir.y * w.x) return false;
    ll a1 = a.x * dir.x + a.y * dir.y, b1 = b.x * dir.x + b.y * dir.y;
    ll c1 = c.x * dir.x + c.y * dir.y, d1 = d.x * dir.x + d.y * dir.y;
    return max(min(a1, b1), min(c1, d1)) <= min(max(a1, b1), max(c1, d1));
}
template <class F> double ternary(F f) {
    double l = 0, r = 1;
    for (int i = 0; i < 60; i++) {
        double x = l + (r - l) / 3, y = r - (r - l) / 3;
        if (f(x) < f(y)) r = y; else l = x;
    }
    return f((l + r) / 2);
}
int main() {
    mt19937 rng(1);
    auto rp = [&](int R) { return P{(ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R}; };
    for (int it = 0; it < 400000; it++) {
        int R = 1 + it % 6;
        P a = rp(R), b = rp(R), c = rp(R), d = rp(R);
        CHECK(segmentsMeet(a, b, c, d) == bruteMeet(a, b, c, d));
        CHECK(onSegment(c, a, b) == bruteMeet(a, b, c, c));
        double ang = atan2(b.y - a.y, b.x - a.x), an2 = atan2(c.y - a.y, c.x - a.x);
        CHECK(fabs((double)cross(a, b, c) - length(b - a) * length(c - a) * sin(an2 - ang)) < 1e-6);
        CHECK(fabs((double)(b - a).dot(c - a) - length(b - a) * length(c - a) * cos(an2 - ang)) < 1e-6);
        if (!(a == b)) {
            D f = project(c, a, b);
            CHECK(near((f - toD(a)).dot(toD(b - a)), (toD(c) - toD(a)).dot(toD(b - a))));
            CHECK(fabs((f - toD(a)).cross(toD(b - a))) < 1e-9);
            CHECK(near(length(f - toD(c)), distToLine(c, a, b)));
        }
        if (!(a == b) && !(c == d)) {
            bool sameLine = cross(a, b, c) == 0 && cross(a, b, d) == 0;
            CHECK(sameLine == (lineKey(a, b) == lineKey(c, d)));
            auto [A, B, C] = lineKey(a, b);
            CHECK(A * a.x + B * a.y == C && A * b.x + B * b.y == C);
            if ((b - a).cross(d - c) != 0) {
                D x = lineIntersection(a, b, c, d);
                CHECK(fabs((x - toD(a)).cross(toD(b - a))) < 1e-9 && fabs((x - toD(c)).cross(toD(d - c))) < 1e-9);
            }
        }
        if (it % 200 == 0) {
            auto at = [](P p, P q, double t) { return D{p.x + (q.x - p.x) * t, p.y + (q.y - p.y) * t}; };
            CHECK(near(distToSegment(c, a, b), ternary([&](double t) { return length(at(a, b, t) - toD(c)); })));
            double best = ternary([&](double s) { D x = at(a, b, s);
                return ternary([&](double t) { return length(at(c, d, t) - x); }); });
            CHECK(fabs(best - segmentDistance(a, b, c, d)) < 1e-5);
        }
    }
    // Extremes: compare with 128-bit arithmetic.
    ll M = 1000000000;
    for (int it = 0; it < 200000; it++) {
        auto big = [&]() { return P{(rng() & 1 ? 1 : -1) * (M - (ll)(rng() % 3)), (rng() & 1 ? 1 : -1) * (M - (ll)(rng() % 3))}; };
        P a = big(), b = big(), c = big();
        __int128 e = (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
        CHECK(e == cross(a, b, c));
    }
    CHECK(P({M, M - 1}).cross(P{M - 1, M - 2}) == -1);
    volatile double u = 1e9, v = 1e9 - 1, w = 1e9 - 2, x = 1e9 - 1, p1 = u * w, p2 = v * x;
    CHECK(p1 - p2 == 0);  // the example of a wrong sign in the chapter
    CHECK(segmentsMeet({-M, -M}, {M, M}, {-M, M}, {M, -M}));
    CHECK(segmentsMeet({1, 1}, {4, 5}, {1, 4}, {5, 2}));
    D q = lineIntersection({1, 1}, {4, 5}, {1, 4}, {5, 2});
    CHECK(near(q.x, 29.0 / 11) && near(q.y, 35.0 / 11));
}
