#include "circles/point.hpp"
#include "circles/intersections.hpp"
#include "circles/tangents.hpp"
#include "circles/min_circle.hpp"
#include "circles/union_area.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;
mt19937 rng(5);
ll rnd(ll a, ll b) { return a + (ll)(rng() % (b - a + 1)); }
int sgn(ll x) { return (x > 0) - (x < 0); }

int main() {
    for (int it = 0; it < 200000; it++) {
        // line-circle, counts compared with exact integer arithmetic
        ll ax = rnd(-9, 9), ay = rnd(-9, 9), bx = rnd(-9, 9), by = rnd(-9, 9), cx = rnd(-9, 9),
           cy = rnd(-9, 9), r = rnd(0, 9);
        P a{(ld)ax, (ld)ay}, b{(ld)bx, (ld)by};
        Circle o{{(ld)cx, (ld)cy}, (ld)r};
        if (ax != bx || ay != by) {
            ll dx = bx - ax, dy = by - ay, cr = dx * (cy - ay) - dy * (cx - ax);
            int want = 1 + sgn(r * r * (dx * dx + dy * dy) - cr * cr);
            auto v = lineCircle(a, b, o);
            CHECK((int)v.size() == want);
            for (P p : v) {
                CHECK(fabsl(len(p - o.c) - r) < 1e-8);
                CHECK(fabsl(cross(b - a, p - a)) / len(b - a) < 1e-8);
            }
            if (want == 2) CHECK(dot(v[1] - v[0], b - a) > 0);
        }
        // circle-circle
        ll ex = rnd(-9, 9), ey = rnd(-9, 9), R = rnd(0, 9);
        Circle q{{(ld)ex, (ld)ey}, (ld)R};
        ll D = (ex - cx) * (ex - cx) + (ey - cy) * (ey - cy);
        if (D) {
            int outer = 1 + sgn(D - (r - R) * (r - R)), inner = 1 + sgn(D - (r + R) * (r + R));
            int want = min(outer, 2 - inner);
            if (sgn(D - (r + R) * (r + R)) == 0) want = 1;
            auto v = circleCircle(o, q);
            CHECK((int)v.size() == want);
            for (P p : v) CHECK(fabsl(len(p - o.c) - r) < 1e-7 && fabsl(len(p - q.c) - R) < 1e-7);
            if (want == 2) CHECK(cross(q.c - o.c, v[0] - o.c) > 0);
            auto t = commonTangents(o, q);
            if (r > 0) {
                CHECK((int)t.size() == (R ? outer + inner : outer));
                set<pair<ll, ll>> lines;
                for (auto [s, u] : t) {
                    CHECK(fabsl(len(s - o.c) - r) < 1e-7 && fabsl(len(u - q.c) - R) < 1e-7);
                    CHECK(fabsl(dot(u - s, s - o.c)) < 1e-5 && fabsl(dot(u - s, u - q.c)) < 1e-5);
                    lines.insert({llroundl(s.x * 1e4), llroundl(s.y * 1e4)});
                }
                CHECK(lines.size() == t.size());
            }
        }
    }
    // smallest enclosing circle against all pairs and triples
    for (int it = 0; it < 20000; it++) {
        int n = rnd(1, 7), C = rnd(1, 6);
        vector<P> p(n);
        for (P& x : p) x = {(ld)rnd(-C, C), (ld)rnd(-C, C)};
        ld best = n == 1 ? 0 : 1e18;
        auto tryc = [&](Circle c) {
            for (P x : p) if (len(x - c.c) > c.r + 1e-9) return;
            best = min(best, c.r);
        };
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) {
            tryc(onDiameter(p[i], p[j]));
            for (int k = 0; k < j; k++)
                if (fabsl(cross(p[j] - p[i], p[k] - p[i])) > 0.5) tryc(circumcircle(p[i], p[j], p[k]));
        }
        Circle s = smallestEnclosingCircle(p, rng());
        CHECK(fabsl(s.r - best) < 1e-8);
        for (P x : p) CHECK(len(x - s.c) < s.r + 1e-8);
    }
    // union area against thin vertical slabs
    for (int it = 0; it < 4000; it++) {
        int n = rnd(0, 6);
        vector<Circle> c(n);
        for (auto& x : c) x = {{(ld)rnd(-4, 4), (ld)rnd(-4, 4)}, (ld)rnd(0, 4)};
        const int S = 1600;
        double area = 0, w = 16.0 / S;
        for (int s = 0; s < S; s++) {
            double x = -8 + (s + .5) * w;
            vector<pair<double, double>> v;
            for (auto& o : c) {
                double h = o.r * o.r - (x - o.c.x) * (x - o.c.x);
                if (h > 0) v.push_back({o.c.y - sqrt(h), o.c.y + sqrt(h)});
            }
            sort(v.begin(), v.end());
            double reach = -1e9;
            for (auto [l, h] : v) { if (h > reach) area += (h - max(l, reach)) * w; reach = max(reach, h); }
        }
        CHECK(fabsl(unionArea(c) - area) < 0.02);
    }
    CHECK(fabsl(unionArea({{{0, 0}, 1}, {{1, 0}, 1}}) - (4 * PI / 3 + sqrtl(3) / 2)) < 1e-12);
    // speed
    vector<P> big(500000);
    for (P& x : big) { ld t = rng() * 1e-9L * 7; x = {1e6L * cosl(t), 1e6L * sinl(t)}; }
    Circle s = smallestEnclosingCircle(big);
    CHECK(fabsl(s.r - 1e6) < 1);
    vector<Circle> many(1500);
    for (auto& x : many) x = {{(ld)rnd(-1000, 1000), (ld)rnd(-1000, 1000)}, (ld)rnd(1, 300)};
    CHECK(unionArea(many) > 0);
}
