#include "convex-hull/monotone_chain.hpp"
#include "convex-hull/hull_search.hpp"
#include "convex-hull/dynamic_hull.hpp"
#include "geometry-primitives/segments.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
// p is a corner iff it is not on a segment between two others and not strictly inside a triangle of others:
// equivalently it is an end of a hull edge. Directed pair (a,b) is a hull side if nothing is on its right.
int main() {
    mt19937 rng(3);
    auto rp = [&](int R) { return P{(ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R}; };
    for (int it = 0; it < 150000; it++) {
        int n = rng() % 11, R = 1 + rng() % 5;
        vector<P> s(n);
        for (auto& x : s) x = rp(R);
        set<P> u(s.begin(), s.end()), onHull, corner;
        for (P a : u) for (P b : u) if (!(a == b)) {
            bool side = true;
            for (P c : u) side &= cross(a, b, c) >= 0;
            if (side) for (P c : u) if (onSegment(c, a, b)) onHull.insert(c);
        }
        if (u.size() == 1) onHull = u;
        for (P c : onHull) {
            bool mid = false;
            for (P a : u) for (P b : u) if (!(a == c) && !(b == c) && onSegment(c, a, b)) mid = true;
            if (!mid) corner.insert(c);
        }
        auto h = convexHull(s), k = convexHull(s, true);
        CHECK(set<P>(h.begin(), h.end()) == corner && h.size() == corner.size());
        CHECK(set<P>(k.begin(), k.end()) == onHull && k.size() == onHull.size());
        int m = h.size();
        if (m) CHECK(h[0] == *u.begin() && k[0] == h[0]);
        if (m >= 3) for (int i = 0; i < m; i++) CHECK(cross(h[i], h[(i + 1) % m], h[(i + 2) % m]) > 0);
        if (m >= 3) for (size_t i = 0; i < k.size(); i++) for (P c : u) CHECK(cross(k[i], k[(i + 1) % k.size()], c) >= 0);
        if (m) {
            rotate(h.begin(), h.begin() + rng() % m, h.end());
            for (int t = 0; t < 4; t++) {
                P d = rp(4);
                int e = extremeVertex(h, d);
                for (P c : h) CHECK(c.dot(d) <= h[e].dot(d));
            }
        }
        if (m >= 3) for (int t = 0; t < 4; t++) {
            P q = rp(R + 2);
            bool out = false;
            for (int i = 0; i < m; i++) out |= cross(h[i], h[(i + 1) % m], q) < 0;
            if (!out) continue;
            int r = rightTangent(h, q), l = leftTangent(h, q);
            for (P c : h) CHECK(cross(q, h[r], c) >= 0 && cross(q, h[l], c) <= 0);
        }
        // dynamic hull
        DynamicHull dh;
        vector<P> pre;
        for (P x : s) {
            dh.add(x); pre.push_back(x);
            auto g = convexHull(pre);
            for (int t = 0; t < 6; t++) {
                P q = rp(R + 1);
                bool in;
                if (g.size() == 1) in = q == g[0];
                else if (g.size() == 2) in = onSegment(q, g[0], g[1]);
                else { in = true; for (size_t i = 0; i < g.size(); i++) in &= cross(g[i], g[(i + 1) % g.size()], q) >= 0; }
                CHECK(dh.contains(q) == in);
            }
        }
        CHECK(!DynamicHull().contains({0, 0}));
    }
    // The table in the chapter.
    vector<P> ex{{0, 1}, {1, 3}, {2, 0}, {3, 2}, {4, 4}, {5, 1}, {6, 3}};
    CHECK((convexHull(ex) == vector<P>{{0, 1}, {2, 0}, {5, 1}, {6, 3}, {4, 4}, {1, 3}}));
    vector<P> hx{{0, 0}, {4, -1}, {7, 1}, {8, 4}, {5, 7}, {1, 5}};
    CHECK(extremeVertex(hx, {1, 2}) == 4 && extremeVertex(hx, {-2, 1}) == 5);
    CHECK(rightTangent(hx, {-5, 1}) == 1 && leftTangent(hx, {-5, 1}) == 5);
    UpperHull uh;
    for (P x : vector<P>{{0, 0}, {2, 3}, {5, 4}, {8, 0}}) uh.add(x);
    CHECK(uh.h.size() == 4);
    uh.add({4, 6});
    CHECK((uh.h == map<ll, ll>{{0, 0}, {4, 6}, {8, 0}}));
    ll M = 1000000000;
    vector<P> big;
    for (int i = 0; i < 200000; i++) { double a = rng() / 4294967296.0 * 6.283185307179586; big.push_back({llround(M * cos(a)), llround(M * sin(a))}); }
    auto h = convexHull(big);
    CHECK(h.size() > 50000);
    DynamicHull dh;
    for (P p : big) dh.add(p);
    CHECK(dh.up.h.size() + dh.down.h.size() >= h.size() && dh.up.h.size() + dh.down.h.size() <= h.size() + 2);
    for (P p : big) CHECK(dh.contains(p));
    for (int i = 0; i < 200000; i++) {
        P d{(ll)rng() % M - M / 2, (ll)rng() % M - M / 2}, q{M + 1 + (ll)(rng() % 1000), (ll)(rng() % M)};
        if (q.x > M) q.x = M, q.y = M - rng() % 1000;
        int e = extremeVertex(h, d), n = h.size();
        CHECK(h[e].dot(d) >= h[(e + 1) % n].dot(d) && h[e].dot(d) >= h[(e + n - 1) % n].dot(d));
        int r = rightTangent(h, q), l = leftTangent(h, q);
        CHECK(cross(q, h[r], h[(r + 1) % n]) >= 0 && cross(q, h[r], h[(r + n - 1) % n]) >= 0);
        CHECK(cross(q, h[l], h[(l + 1) % n]) <= 0 && cross(q, h[l], h[(l + n - 1) % n]) <= 0);
        CHECK(l != r);
    }
}
