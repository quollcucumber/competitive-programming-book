#include "half-plane-intersection/half.hpp"
#include "half-plane-intersection/intersect.hpp"
#include "half-plane-intersection/lp.hpp"
#include "half-plane-intersection/largest_circle.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rnd64(11);
ll rnd(ll a, ll b) { return a + (ll)(rnd64() % (unsigned long long)(b - a + 1)); }
using Poly = vector<pair<ld, ld>>;
ld area(const Poly& p) {
    ld s = 0;
    for (size_t i = 0; i < p.size(); i++) {
        auto [x, y] = p[i]; auto [u, v] = p[(i + 1) % p.size()];
        s += x * v - y * u;
    }
    return s / 2;
}
// brute force: cut the box by one half-plane after another
Poly cut(const Poly& p, ld a, ld b, ld c) {
    Poly r;
    for (size_t i = 0; i < p.size(); i++) {
        auto [x, y] = p[i]; auto [u, v] = p[(i + 1) % p.size()];
        ld s = a * x + b * y + c, t = a * u + b * v + c;
        if (fabsl(s) < 1e-13) s = 0;
        if (fabsl(t) < 1e-13) t = 0;
        if (s >= 0) r.push_back(p[i]);
        if ((s > 0 && t < 0) || (s < 0 && t > 0))
            r.push_back({x + (u - x) * s / (s - t), y + (v - y) * s / (s - t)});
    }
    return r;
}
int main() {
    int empties = 0, full = 0, degenerate = 0;
    for (int it = 0; it < 120000; it++) {
        int n = rnd(0, 8), A = rnd(1, 4), C = rnd(0, 12);
        ll M = rnd(1, 20);
        vector<Half> h(n);
        for (auto& x : h) do x = {rnd(-A, A), rnd(-A, A), rnd(-C / 2, C)}; while (!x.a && !x.b);
        Poly p = {{-M, -M}, {M, -M}, {M, M}, {-M, M}};
        for (auto& x : h) p = cut(p, x.a, x.b, x.c);
        auto e = intersect(h, M);
        ld want = p.size() ? area(p) : 0;
        if (want < 1e-9) { CHECK(e.empty()); empties++; }
        else {
            CHECK(e.size() >= 3); full++;
            auto q = corners(e);
            CHECK(fabsl(area(q) - want) < 1e-9);
            for (size_t i = 0; i < q.size(); i++) {      // every edge has positive length
                auto [x, y] = q[i]; auto [u, v] = q[(i + 1) % q.size()];
                CHECK(hypotl(x - u, y - v) > 1e-9);
            }
        }
        // linear program against the corners left by the cuts
        ld gx = rnd(-3, 3), gy = rnd(-3, 3);
        vector<Row> rows;
        for (auto& x : h) rows.push_back({(ld)x.a, (ld)x.b, (ld)x.c});
        auto best = solveLP(rows, gx, gy, M);
        // the cut may lose or keep a single point through rounding, so candidates are exact:
        vector<Half> all = h;
        for (Half b : {Half{1, 0, M}, {0, 1, M}, {-1, 0, M}, {0, -1, M}}) all.push_back(b);
        bool any = false; ld top = -1e18;
        for (auto& f : all) for (auto& g : all) if (turn(f, g) > 0) {
            bool ok = true;
            for (auto& x : all) ok &= valueAt(f, g, x) >= 0;
            if (!ok) continue;
            ld d = turn(f, g), x = (f.b * g.c - g.b * f.c) / d, y = (g.a * f.c - f.a * g.c) / d;
            any = true; top = max(top, gx * x + gy * y);
        }
        CHECK(best.has_value() == any);
        if (any) {
            CHECK(fabsl(gx * best->first + gy * best->second - top) < 1e-8);
            for (auto& x : all) CHECK(x.a * best->first + x.b * best->second + x.c > -1e-8);
            if (want < 1e-9) degenerate++;
        }
        if (it % 40 == 0) {   // largest circle against a descent on the concave distance
            ld got = largestCircle(rows, M);
            CHECK((got < 0) == !any);
            if (any && n) {
                auto f = [&](ld x, ld y) {
                    ld m = 1e18;
                    for (auto& w : rows) m = min(m, (w.a * x + w.b * y + w.c) / hypotl(w.a, w.b));
                    return m;
                };
                auto fx = [&](ld x) {
                    ld l = -M, r = M;
                    for (int k = 0; k < 90; k++) {
                        ld a = l + (r - l) / 3, b = r - (r - l) / 3;
                        if (f(x, a) < f(x, b)) l = a; else r = b;
                    }
                    return f(x, l);
                };
                ld l = -M, r = M;
                for (int k = 0; k < 90; k++) {
                    ld a = l + (r - l) / 3, b = r - (r - l) / 3;
                    if (fx(a) < fx(b)) l = a; else r = b;
                }
                CHECK(fabsl(min((ld)M, fx(l)) - got) < 1e-6);
            }
        }
    }
    CHECK(empties > 1000 && full > 1000 && degenerate > 1000);
    // the example in the chapter
    vector<Half> ex = {{1,0,0},{0,1,0},{-1,0,5},{-1,-1,6},{0,-1,4},{1,-2,2},{2,-1,-1}};
    auto e = intersect(ex, 100);
    auto c = corners(e);
    CHECK(e.size() == 5);
    CHECK(fabsl(c[1].first - 5) < 1e-12 && fabsl(c[1].second - 1) < 1e-12);
    CHECK(fabsl(largestCircle({{0,1,0},{4,-3,0},{-4,-3,24}}, 100) - 1.5) < 1e-9);
    // extremes: points up to 1e9, exact arithmetic must not overflow
    const ll B = 1000000000;
    auto sq = intersect({leftOf(-B,-B,B,-B), leftOf(B,-B,B,B), leftOf(B,B,-B,B), leftOf(-B,B,-B,-B),
                         leftOf(-B,-B,B,B)}, 4 * B);
    CHECK(sq.size() == 3 && fabsl(area(corners(sq)) - 2.0L * B * B) < 1);
    // speed
    int n = 500000;
    vector<Half> big; vector<Row> rows;
    for (int i = 0; i < n; i++) {
        double t = i * 2 * acos(-1) / n;
        ll a = llround(1e9 * cos(t)), b = llround(1e9 * sin(t));
        big.push_back({a, b, (ll)1e18 + rnd(0, 1000)}); rows.push_back({(ld)a, (ld)b, 1e18L});
    }
    CHECK(intersect(big, 4 * B).size() > 1000);
    CHECK(fabsl(largestCircle(rows, 4e9L) - 1e9L) < 10);
}
