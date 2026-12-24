#include "kd-tree/kd_tree.hpp"
#include "kd-tree/growing.hpp"
#include "kd-tree/quadtree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(5);
ll rnd(ll a, ll b) { return a + (ll)(rng() % (unsigned long long)(b - a + 1)); }
double now() { return double(clock()) / CLOCKS_PER_SEC; }

int main() {
    for (int it = 0; it < 6000; it++) {
        int n = rnd(0, it % 50 == 0 ? 200 : 25);
        ll R = it % 7 == 0 ? 1000000000 : rnd(0, 15);
        vector<Site> s;
        for (int i = 0; i < n; i++) s.push_back({rnd(-R, R), rnd(-R, R), i});
        KdTree t(s);
        GrowingKdTree g;
        QuadTree q(5);
        for (int i = 0; i <= n; i++) {
            if (i < n && R > 15) g.insert(s[i]);
            else if (i < n) g.insert(s[i]), q.add(s[i].x + 15, s[i].y + 15, i - 7);
            if (i < n && rnd(0, 3)) continue;
            ll x = rnd(-R, R), y = rnd(-R, R), d = LLONG_MAX;
            for (int j = 0; j < min(n, i + 1); j++)
                d = min(d, (s[j].x - x) * (s[j].x - x) + (s[j].y - y) * (s[j].y - y));
            auto check = [&](Nearest a, int upto) {
                CHECK(a.d2 == d && (a.id >= 0) == (upto > 0));
                if (upto) {
                    CHECK(a.id < upto);
                    CHECK((s[a.id].x - x) * (s[a.id].x - x) + (s[a.id].y - y) * (s[a.id].y - y) == d);
                }
            };
            check(g.nearest(x, y), min(n, i + 1));
            Box b{rnd(-R, R), rnd(-R, R), rnd(-R, R), rnd(-R, R)};
            int c = 0;
            ll w = 0;
            for (int j = 0; j < min(n, i + 1); j++)
                if (b.x1 <= s[j].x && s[j].x <= b.x2 && b.y1 <= s[j].y && s[j].y <= b.y2) c++, w += j - 7;
            CHECK(g.count(b) == c);
            if (R <= 15) CHECK(b.x1 > b.x2 || b.y1 > b.y2 ||
                               q.sum(b.x1 + 15, b.y1 + 15, b.x2 + 16, b.y2 + 16) == w);
            if (i == n) {
                Nearest a;
                t.nearest(0, n, x, y, a);
                check(a, n);
                CHECK(t.count(0, n, b) == c);
            }
        }
    }
    const int n = 200000;
    const ll B = 1000000000;
    vector<Site> s;
    for (int i = 0; i < n; i++) s.push_back({rnd(-B, B), rnd(-B, B), i});
    double a = now();
    KdTree t(s);
    double b = now();
    ll sum = 0;
    for (int i = 0; i < n; i++) {
        Nearest e;
        t.nearest(0, n, rnd(-B, B), rnd(-B, B), e);
        sum += e.d2 & 1;
    }
    double c = now();
    for (int i = 0; i < n; i++) {
        ll x = rnd(-B, B), y = rnd(-B, B), X = rnd(-B, B), Y = rnd(-B, B);
        sum += t.count(0, n, {min(x, X), min(y, Y), max(x, X), max(y, Y)}) & 1;
    }
    double d = now();
    GrowingKdTree g;
    for (auto& v : s) g.insert(v);
    double e = now();
    for (int i = 0; i < n; i++) sum += g.nearest(rnd(-B, B), rnd(-B, B)).d2 & 1;
    double f = now();
    QuadTree q(20);
    for (int i = 0; i < n; i++) q.add(rnd(0, (1 << 20) - 1), rnd(0, (1 << 20) - 1), 1);
    for (int i = 0; i < 20000; i++) {
        int x = rnd(0, 1 << 20), y = rnd(0, 1 << 20), X = rnd(0, 1 << 20), Y = rnd(0, 1 << 20);
        sum += q.sum(min(x, X), min(y, Y), max(x, X), max(y, Y)) & 1;
    }
    double h = now();
    cerr << "n=q=200000 build " << b - a << " nearest " << c - b << " count " << d - c << " insert "
         << e - d << " nearest " << f - e << " quadtree(20000 queries) " << h - f << " " << sum << "\n";
    CHECK(h - a < 15);
}
