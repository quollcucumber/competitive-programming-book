#include "polygons/area.hpp"
#include "polygons/centroid.hpp"
#include "polygons/point_in_polygon.hpp"
#include "polygons/convex_location.hpp"
#include "polygons/cut.hpp"
#include "convex-hull/monotone_chain.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
bool near(double a, double b, double e = 1e-6) { return fabs(a - b) <= e * max({1.0, fabs(a), fabs(b)}); }
double areaD(const vector<D>& p) {
    double s = 0;
    for (size_t i = 0; i < p.size(); i++) s += p[i].cross(p[(i + 1) % p.size()]);
    return s / 2;
}
int main() {
    mt19937 rng(2);
    auto rp = [&](int R) { return P{(ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R}; };
    int simple = 0, conv = 0;
    for (int it = 0; it < 150000; it++) {
        int n = 3 + rng() % 6, R = 2 + rng() % 4;
        vector<P> p(n);
        for (auto& x : p) x = rp(R);
        // untangle by 2-opt style reversals, then keep only really simple polygons
        for (int k = 0; k < 30; k++) for (int i = 0; i < n; i++) for (int j = i + 2; j < n; j++) {
            if (i == 0 && j == n - 1) continue;
            if (segmentsMeet(p[i], p[i + 1], p[j], p[(j + 1) % n])) reverse(p.begin() + i + 1, p.begin() + j + 1);
        }
        bool ok = true;
        for (int i = 0; i < n; i++) {
            P a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
            if (a == b || onSegment(c, a, b) || onSegment(a, b, c)) ok = false;
            for (int j = i + 2; j < n; j++) if (!(i == 0 && j == n - 1) && segmentsMeet(a, b, p[j], p[(j + 1) % n])) ok = false;
        }
        if (!ok) continue;
        simple++;
        // independent location: winding number from summed angles
        ll in = 0, on = 0;
        for (int x = -R - 1; x <= R + 1; x++) for (int y = -R - 1; y <= R + 1; y++) {
            P q{x, y};
            bool bd = false;
            double turn = 0;
            for (int i = 0; i < n; i++) {
                P a = p[i] - q, b = p[(i + 1) % n] - q;
                bd |= a.cross(b) == 0 && a.dot(b) <= 0;
                turn += atan2((double)a.cross(b), (double)a.dot(b));
            }
            int real = bd ? 0 : fabs(turn) > 3 ? 1 : -1;
            in += real == 1, on += real == 0;
            CHECK(whereInPolygon(p, q) == real);
        }
        CHECK(in == interiorPoints(p) && on == boundaryPoints(p));
        // area and centroid by integrating horizontal slices exactly between integer heights
        double A = 0, cx = 0, cy = 0;
        for (int i = 0; i < n; i++) {
            P a = p[i], b = p[(i + 1) % n];
            double c = a.cross(b); A += c / 2;
            cx += c * (a.x + b.x) / 6; cy += c * (a.y + b.y) / 6;
        }
        CHECK(near(A * 2, doubledArea(p)));
        D g = centroid(p);
        CHECK(near(g.x, cx / A) && near(g.y, cy / A));
    }
    for (int it = 0; it < 100000; it++) {
        int n = 3 + rng() % 10, R = 2 + rng() % 5;
        vector<P> s(n);
        for (auto& x : s) x = rp(R);
        auto h = convexHull(s);
        if (h.size() < 3) continue;
        conv++;
        rotate(h.begin(), h.begin() + rng() % h.size(), h.end());
        for (int x = -R - 1; x <= R + 1; x++) for (int y = -R - 1; y <= R + 1; y++)
            CHECK(whereInConvex(h, {x, y}) == whereInPolygon(h, {x, y}));
        P a = rp(R), b = rp(R);
        if (a == b) continue;
        vector<D> hd;
        for (P q : h) hd.push_back(toD(q));
        auto L = cutLeft(hd, toD(a), toD(b)), Q = cutLeft(hd, toD(b), toD(a));
        CHECK(near(areaD(L) + areaD(Q), doubledArea(h) / 2.0));
        for (D q : L) CHECK(toD(b - a).cross(q - toD(a)) > -1e-7);
        for (D q : Q) CHECK(toD(b - a).cross(q - toD(a)) < 1e-7);
        for (auto* poly : {&L, &Q}) for (D q : *poly) for (size_t i = 0; i < hd.size(); i++)
            CHECK((hd[(i + 1) % hd.size()] - hd[i]).cross(q - hd[i]) > -1e-7);
        bool left = false;
        for (P q : h) left |= cross(a, b, q) >= 0;
        CHECK(left == !L.empty());
    }
    CHECK(simple > 10000 && conv > 50000);
    ll M = 1000000000;
    vector<P> sq{{-M, -M}, {M, -M}, {M, M}, {-M, M}};
    CHECK(doubledArea(sq) == 8 * M * M);
    CHECK(whereInConvex(sq, {M, 0}) == 0 && whereInConvex(sq, {M - 1, 0}) == 1);
    // the examples in the chapter
    vector<P> ex{{1, 1}, {6, 1}, {5, 5}, {4, 2}, {2, 5}};
    CHECK(doubledArea(ex) == 23 && boundaryPoints(ex) == 9 && interiorPoints(ex) == 8);
    CHECK(whereInPolygon(ex, {2, 2}) == 1);
    vector<P> six{{1, 0}, {5, 1}, {7, 4}, {5, 7}, {2, 6}, {0, 3}};
    CHECK(whereInConvex(six, {5, 5}) == 1);
    auto cutEx = cutLeft({{0, 0}, {6, 0}, {6, 4}, {0, 4}}, {0, 3}, {6, 0});
    CHECK(cutEx.size() == 4 && near(areaD(cutEx), 15));
    vector<P> ell{{0, 0}, {6, 0}, {6, 2}, {2, 2}, {2, 6}, {0, 6}};
    D g = centroid(ell);
    CHECK(near(g.x, 2.2) && near(g.y, 2.2) && doubledArea(ell) == 40);
    // a convex polygon with 200000 corners: edges sorted by direction
    vector<P> e;
    for (int x = 1; e.size() < 50000; x++) for (int y = 1; y <= x && e.size() < 50000; y++) if (gcd(x, y) == 1) {
        e.push_back({x, y}); if (x != y) e.push_back({y, x}); }
    vector<P> all;
    for (P v : e) { all.push_back(v); all.push_back({-v.y, v.x}); all.push_back(v * -1); all.push_back({v.y, -v.x}); }
    sort(all.begin(), all.end(), [](P a, P b) { auto h = [](P v) { return v.y < 0 || (v.y == 0 && v.x < 0); };
        return h(a) != h(b) ? h(a) < h(b) : a.cross(b) > 0; });
    vector<P> big; P cur{0, 0};
    for (P v : all) { big.push_back(cur); cur = cur + v; }
    CHECK(cur == P({0, 0}) && big.size() >= 200000);
    ll cnt = 0;
    for (int i = 0; i < 200000; i++) cnt += whereInConvex(big, big[rng() % big.size()]) == 0;
    CHECK(cnt == 200000);
    for (int i = 0; i < 300; i++) { P q = big[rng() % big.size()] + rp(3); CHECK(whereInConvex(big, q) == whereInPolygon(big, q)); }
}
