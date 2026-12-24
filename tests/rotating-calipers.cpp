#include "rotating-calipers/diameter.hpp"
#include "rotating-calipers/width.hpp"
#include "rotating-calipers/min_rectangle.hpp"
#include "rotating-calipers/minkowski.hpp"
#include "rotating-calipers/polygon_distance.hpp"
#include "convex-hull/monotone_chain.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
bool near(double a, double b, double e = 1e-6) { return fabs(a - b) <= e * max({1.0, fabs(a), fabs(b)}); }
int main() {
    mt19937 rng(4);
    auto rp = [&](int R) { return P{(ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R}; };
    auto hull = [&](int maxn, int R) {
        vector<P> s(1 + rng() % maxn);
        for (auto& x : s) x = rp(R);
        auto h = convexHull(s);
        rotate(h.begin(), h.begin() + rng() % h.size(), h.end());
        return h;
    };
    for (int it = 0; it < 150000; it++) {
        int R = 1 + rng() % 7;
        auto h = hull(10, R);
        int n = h.size();
        ll d = 0;
        for (P a : h) for (P b : h) d = max(d, (a - b).norm2());
        CHECK(d == squaredDiameter(h));
        double w = n > 2 ? 1e18 : 0, area = n > 2 ? 1e18 : 0;
        if (n > 2) for (int i = 0; i < n; i++) {
            P e = h[(i + 1) % n] - h[i];
            ll lo = LLONG_MAX, hi = LLONG_MIN, l2 = lo, h2 = hi;
            for (P p : h) lo = min(lo, e.dot(p)), hi = max(hi, e.dot(p)), l2 = min(l2, e.cross(p)), h2 = max(h2, e.cross(p));
            w = min(w, (h2 - l2) / sqrt((double)e.norm2()));
            area = min(area, (double)(h2 - l2) * (hi - lo) / e.norm2());
        }
        CHECK(near(w, minWidth(h)) && near(area, minRectangleArea(h)));
        if (it % 500 == 0 && n > 2) {  // the flush-side claims themselves, by trying many angles
            double w2 = 1e18, a2 = 1e18;
            for (int k = 0; k < 20000; k++) {
                double t = k * M_PI / 20000, c = cos(t), s = sin(t), lo = 1e18, hi = -1e18, l2 = 1e18, h2 = -1e18;
                for (P p : h) { double u = c * p.x + s * p.y, v = -s * p.x + c * p.y;
                    lo = min(lo, u), hi = max(hi, u), l2 = min(l2, v), h2 = max(h2, v); }
                w2 = min(w2, hi - lo); a2 = min(a2, (hi - lo) * (h2 - l2));
            }
            CHECK(w2 >= w - 1e-9 && w2 <= w + 0.01 && a2 >= area - 1e-9 && a2 <= area + 0.1);
        }
        auto g = hull(8, R);
        vector<P> sums;
        for (P a : h) for (P b : g) sums.push_back(a + b);
        auto want = convexHull(sums), got = minkowskiSum(h, g);
        CHECK(want.size() == got.size());
        rotate(got.begin(), min_element(got.begin(), got.end()), got.end());
        CHECK(want == got);
        if (n >= 3 && g.size() >= 3) {
            P sh = rp(3 * R);
            for (P& q : g) q = q + sh;
            double best = 1e18;
            int m = g.size();
            for (int i = 0; i < n; i++) for (int j = 0; j < m; j++)
                best = min(best, segmentDistance(h[i], h[(i + 1) % n], g[j], g[(j + 1) % m]));
            bool gin = true, hin = true;
            for (int i = 0; i < n; i++) gin &= cross(h[i], h[(i + 1) % n], g[0]) >= 0;
            for (int j = 0; j < m; j++) hin &= cross(g[j], g[(j + 1) % m], h[0]) >= 0;
            if (gin || hin) best = 0;
            CHECK(near(best, polygonDistance(h, g)));
        }
    }
    // the example hull in the chapter
    vector<P> ex{{0, 0}, {8, 6}, {8, 11}, {1, 7}, {-2, 4}};
    CHECK(squaredDiameter(ex) == 185);
    CHECK(near(minWidth(ex), 5) && near(minRectangleArea(ex), 65));
    CHECK((minkowskiSum({{0, 0}, {3, 0}, {1, 2}}, {{0, 0}, {2, 1}, {0, 2}}) ==
           vector<P>{{0, 0}, {3, 0}, {5, 1}, {3, 3}, {1, 4}, {0, 2}}));
    CHECK(near(polygonDistance({{0, 0}, {2, 0}, {0, 2}}, {{4, 3}, {6, 3}, {6, 5}}), 5 / sqrt(2.0)));
    ll M = 1000000000;
    vector<P> big;
    for (int i = 0; i < 1000000; i++) { double a = rng() / 4294967296.0 * 6.283185307179586; big.push_back({llround(M * cos(a)), llround(M * sin(a))}); }
    auto h = convexHull(big);
    double dia = sqrt((double)squaredDiameter(h));
    CHECK(dia > 1.999999 * M && dia < 2.000001 * M);
    CHECK(near(minWidth(h), 2.0 * M, 1e-5) && near(minRectangleArea(h), 4.0 * M * M, 1e-5));
    for (P& p : h) p.x /= 2, p.y /= 2;
    h = convexHull(h);
    auto s = minkowskiSum(h, h);
    CHECK(s.size() == h.size());
}
