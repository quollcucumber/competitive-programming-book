#include "sweep-line-geometry/closest_pair.hpp"
#include "sweep-line-geometry/any_intersection.hpp"
#include "sweep-line-geometry/union_area.hpp"
#include "sweep-line-geometry/angular_sort.hpp"
#include "sweep-line-geometry/half_plane_count.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int main() {
    mt19937 rng(5);
    auto rp = [&](int R) { return P{(ll)(rng() % (2 * R + 1)) - R, (ll)(rng() % (2 * R + 1)) - R}; };
    int yes = 0, no = 0;
    for (int it = 0; it < 200000; it++) {
        int n = 2 + rng() % 9, R = 1 + rng() % 12;
        vector<P> p(n);
        for (auto& x : p) x = rp(R);
        ll best = LLONG_MAX;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) best = min(best, (p[i] - p[j]).norm2());
        CHECK(best == closestPair(p));

        n = rng() % 9;
        vector<pair<P, P>> s(n);
        for (auto& [a, b] : s) {
            a = rp(R);
            int L = 1 + rng() % 4;
            b = rng() % 3 ? a + rp(L) : rp(R);
            if (rng() % 6 == 0) b.x = a.x;
            if (rng() % 6 == 0) b.y = a.y;
        }
        bool any = false;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) any |= segmentsMeet(s[i].first, s[i].second, s[j].first, s[j].second);
        auto [i, j] = findIntersection(s);
        CHECK(any == (i != -1));
        if (any) CHECK(i != j && segmentsMeet(s[i].first, s[i].second, s[j].first, s[j].second));
        any ? yes++ : no++;

        int C = 2 + rng() % 9;
        vector<Rect> r(rng() % 7);
        for (auto& q : r) {
            q.x1 = rng() % C, q.y1 = rng() % C;
            q.x2 = q.x1 + 1 + rng() % (C - q.x1), q.y2 = q.y1 + 1 + rng() % (C - q.y1);
        }
        ll cells = 0;
        for (int x = 0; x < C; x++) for (int y = 0; y < C; y++) {
            bool in = false;
            for (auto& q : r) in |= q.x1 <= x && x < q.x2 && q.y1 <= y && y < q.y2;
            cells += in;
        }
        CHECK(cells == unionArea(r));

        vector<P> v(rng() % 9);
        for (auto& x : v) x = rp(1 + R % 4);
        P o = rp(2);
        int want = 0;
        for (P q : v) want += q == o;
        for (P q : v) for (int sg : {1, -1}) if (!(q == o)) {
            int c = 0;
            for (P x : v) c += sg * cross(o, q, x) >= 0;
            want = max(want, c);
        }
        CHECK(want == bestHalfPlane(v, o));
        vector<P> nz;
        for (P q : v) if (!(q == P{0, 0})) nz.push_back(q);
        auto ang = [](P a) { double t = atan2((double)a.y, (double)a.x); return t < -1e-12 ? t + 2 * M_PI : t; };
        for (P a : nz) for (P b : nz) CHECK(angleLess(a, b) == (ang(a) < ang(b) - 1e-9));
    }
    CHECK(yes > 30000 && no > 30000);
    // the examples in the chapter
    CHECK(closestPair({{0, 0}, {1, 5}, {3, 2}, {4, 6}, {5, 3}, {7, 1}}) == 5);
    CHECK(unionArea({{1, 1, 5, 4}, {3, 2, 7, 6}, {4, 0, 6, 3}}) == 27);
    CHECK(bestHalfPlane({{3, 1}, {1, 2}, {-2, 2}, {-3, -1}, {1, -3}}, {0, 0}) == 4);
    auto exMeet = findIntersection({{{0, 1}, {10, 6}}, {{1, 3}, {4, 4}}, {{2, 6}, {10, 3}}, {{3, 8}, {8, 7}}});
    CHECK(exMeet == make_pair(0, 2));
    ll M = 1000000000;
    vector<P> p(200000);
    for (auto& x : p) x = {(ll)(rng() % (2 * M + 1)) - M, (ll)(rng() % (2 * M + 1)) - M};
    closestPair(p);
    CHECK(closestPair({{-M, -M}, {M, M}}) == 8 * M * M);
    for (auto& x : p) x.x = 7;  // all on one vertical line
    closestPair(p);
    CHECK(bestHalfPlane(p, {8, 0}) >= 100000);
    vector<P> grid;
    for (int i = 0; i < 450; i++) for (int j = 0; j < 450; j++) grid.push_back({i * 1000, j * 1000});
    CHECK(closestPair(grid) == 1000000);
    // Many long, nearly parallel, disjoint segments; then one that crosses.
    vector<pair<P, P>> s;
    for (int i = 0; i < 200000; i++) s.push_back({{-M + (ll)(rng() % 1000), i * 5000LL - M / 2}, {M - (ll)(rng() % 1000), i * 5000LL - M / 2 + 4000}});
    shuffle(s.begin(), s.end(), rng);
    CHECK(findIntersection(s).first == -1);
    s.push_back({{0, -M}, {1, -M / 2 + 7000}});
    CHECK(findIntersection(s).first != -1);
    vector<Rect> r;
    for (int i = 0; i < 200000; i++) r.push_back({i, i, 1000000000 - i, 1000000000 - i});
    CHECK(unionArea(r) == M * M);
}
