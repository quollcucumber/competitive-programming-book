#include "geometry-3d-transforms/vec3.hpp"
#include "geometry-3d-transforms/planes.hpp"
#include "geometry-3d-transforms/hull3.hpp"
#include "geometry-3d-transforms/inversion.hpp"
#include "geometry-3d-transforms/most_on_circle.hpp"
#include "geometry-3d-transforms/farthest.hpp"
#include "geometry-3d-transforms/manhattan_mst.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(11);
ll rnd(ll a, ll b) { return a + (ll)(rng() % (unsigned long long)(b - a + 1)); }
double now() { return double(clock()) / CLOCKS_PER_SEC; }
bool near(ld a, ld b, ld e = 1e-9L) { return fabsl(a - b) <= e * max({1.0L, fabsl(a), fabsl(b)}); }
D3 rd() { return {(ld)rnd(-9, 9), (ld)rnd(-9, 9), (ld)rnd(-9, 9)}; }

void planes() {
    for (int it = 0; it < 20000; it++) {
        D3 p = rd(), a = rd(), n = rd(), u = rd(), q = rd(), v = rd();
        if (n.len() == 0 || u.len() == 0 || v.len() == 0) continue;
        D3 f = footOnPlane(p, a, n);
        CHECK(near(n.dot(f - a), 0) && near((f - p).len(), planeDist(p, a, n)));
        if (n.dot(u) != 0) {
            D3 h = lineMeetsPlane(p, u, a, n);
            CHECK(near(n.dot(h - a), 0, 1e-8L) && near((h - p).cross(u).len(), 0, 1e-8L));
        }
        // minimise |p + s u - q - t v|^2: for fixed s take the best t, ternary search on s
        auto g = [&](ld s) {
            D3 w = p + u * s - q;
            return (w - v * (w.dot(v) / v.dot(v))).len();
        };
        ld lo = -1e5, hi = 1e5;
        for (int k = 0; k < 150; k++) {
            ld x = (2 * lo + hi) / 3, y = (lo + 2 * hi) / 3;
            (g(x) < g(y) ? hi : lo) = g(x) < g(y) ? y : x;
        }
        CHECK(near(g(lo), lineDist(p, u, q, v), 1e-6L));
        D3 k = u * (1 / u.len());
        ld t = rnd(-300, 300) / 100.0L;
        D3 r = rotate(p, k, t);
        CHECK(near(r.len(), p.len()) && near(r.dot(k), p.dot(k)));
        D3 pp = p - k * k.dot(p), rr = r - k * k.dot(r);
        CHECK(near(pp.dot(rr), pp.dot(pp) * cosl(t)));
        CHECK(near(k.dot(pp.cross(rr)), pp.dot(pp) * sinl(t)));
    }
}

void hulls() {
    int flat = 0;
    for (int it = 0; it < 30000; it++) {
        int n = rnd(0, 9);
        ll R = it % 10 == 0 ? 1000000000 : rnd(0, 4);
        vector<I3> p(n);
        for (auto& v : p) v = {rnd(-R, R), rnd(-R, R), rnd(-R, R)};
        auto h = hull3(p);
        // brute force: supporting planes, area by 2D hull of the points in each plane
        ld area = 0, vol6 = 0;
        set<vector<int>> planesSeen;
        bool solid = false;
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int c = 0; c < n; c++) {
            I3 m = (p[b] - p[a]).cross(p[c] - p[a]);
            if (!m.x && !m.y && !m.z) continue;
            vector<int> on;
            bool ok = true, below = false;
            for (int d = 0; d < n; d++) {
                i128 v = volume6(p[a], p[b], p[c], p[d]);
                if (v > 0) ok = false;
                if (v < 0) below = true;
                if (v == 0) on.push_back(d);
            }
            if (below) solid = true;
            if (!ok || !below || !planesSeen.insert(on).second) continue;
            // polygon area: directed edges with all others on the left
            ld s = 0;
            D3 nn{(ld)m.x, (ld)m.y, (ld)m.z};
            nn = nn * (1 / nn.len());
            set<tuple<ll, ll, ll, ll, ll, ll>> done;
            for (int u : on) for (int v : on) {
                I3 e = p[v] - p[u];
                if (!e.x && !e.y && !e.z) continue;
                bool good = true;
                for (int w : on) {
                    I3 cr = e.cross(p[w] - p[u]);
                    ld side = nn.dot(D3{(ld)cr.x, (ld)cr.y, (ld)cr.z});
                    if (side < -1e-6L) good = false;
                    if (!cr.x && !cr.y && !cr.z) {      // keep only the longest edge
                        I3 f = p[w] - p[u];
                        if (f.dot(e) < 0 || f.len() > e.len() + 1e-9L) good = false;
                    }
                }
                if (!good || !done.insert({p[u].x, p[u].y, p[u].z, p[v].x, p[v].y, p[v].z}).second) continue;
                I3 cr = (p[u] - p[on[0]]).cross(p[v] - p[on[0]]);
                s += nn.dot(D3{(ld)cr.x, (ld)cr.y, (ld)cr.z}) / 2;
            }
            area += s;
            I3 q = p[a] - p[0];
            vol6 += 2 * s * nn.dot(D3{(ld)q.x, (ld)q.y, (ld)q.z});
        }
        if (!solid) { CHECK(h.empty()); flat++; continue; }
        CHECK(near(surfaceArea(p, h), area, 1e-8L) && near(volume(p, h) * 6, vol6, 1e-7L));
        set<pair<int, int>> e;
        set<int> used;
        for (auto f : h) {
            for (auto d : p) CHECK(volume6(p[f.a], p[f.b], p[f.c], d) <= 0);
            for (auto s : {pair(f.a, f.b), pair(f.b, f.c), pair(f.c, f.a)}) CHECK(e.insert(s).second);
            used.insert(f.a), used.insert(f.b), used.insert(f.c);
        }
        for (auto [u, v] : e) CHECK(e.count({v, u}));
        CHECK(h.size() == 2 * used.size() - 4);
    }
    CHECK(flat > 100);
    for (int shape = 0; shape < 2; shape++) {
        int n = shape ? 2500 : 5000;
        vector<I3> p(n);
        for (auto& v : p) {
            if (!shape) { v = {rnd(-1000000000, 1000000000), rnd(-1000000000, 1000000000), rnd(-1000000000, 1000000000)}; continue; }
            normal_distribution<double> g;
            D3 u{g(rng), g(rng), g(rng)};
            u = u * (1e9L / u.len());
            v = {(ll)u.x, (ll)u.y, (ll)u.z};
        }
        double t = now();
        auto h = hull3(p);
        cerr << "hull n=" << n << " faces " << h.size() << ": " << now() - t << " s\n";
        CHECK(now() - t < 6);
        if (shape) CHECK(near(volume(p, h), 4 * PI / 3 * 1e27L, 0.01L));
    }
}

void inversions() {
    auto rp = [&] { return P{(ld)rnd(-9, 9), (ld)rnd(-9, 9)}; };
    for (int it = 0; it < 20000; it++) {
        P o = rp(), a = rp(), b = rp();
        ld k = rnd(1, 30), t = rnd(0, 628) / 100.0L;
        Circle c{rp(), (ld)rnd(1, 9)};
        if (len2(a - o) > 0) {
            P q = invert(a, o, k);
            CHECK(near(len(q - o) * len(a - o), k) && near(cross(a - o, q - o), 0) && dot(a - o, q - o) > 0);
            CHECK(len(invert(q, o, k) - a) < 1e-9L);
            if (len2(b - o) > 0) {
                P r = invert(b, o, k);
                CHECK(near(len(q - r), k * len(a - b) / len(a - o) / len(b - o)));
            }
        }
        if (len2(c.c - o) != c.r * c.r) {
            Circle d = invertCircle(c, o, k);
            P q = invert(c.c + P{cosl(t), sinl(t)} * c.r, o, k);
            CHECK(near(len(q - d.c), d.r, 1e-7L));
        }
        if (len2(a - b) > 0 && fabsl(cross(b - a, o - a)) > 0.5) {
            Circle d = invertLine(a, b, o, k);
            CHECK(near(len(invert(a + (b - a) * t, o, k) - d.c), d.r) && near(len(o - d.c), d.r));
        }
    }
    for (int it = 0; it < 10000; it++) {
        int n = rnd(0, 9);
        ll R = it % 5 == 0 ? 1000000 : 4;
        set<pair<ll, ll>> s;
        for (int i = 0; i < n; i++) s.insert({rnd(-R, R), rnd(-R, R)});
        s.erase({0, 0});
        vector<pair<ll, ll>> p(s.begin(), s.end());
        n = p.size();
        int best = min(n, 1);
        for (auto [ax, ay] : p) for (auto [bx, by] : p) {
            i128 x = (i128)ax * by - (i128)ay * bx, A = ax * ax + ay * ay, B = bx * bx + by * by;
            if (x == 0) continue;
            int c = 0;                                  // centre (cx, cy) / (2 x)
            i128 cx = A * by - B * ay, cy = B * ax - A * bx;
            for (auto [u, v] : p) c += x * (u * u + v * v) == cx * u + cy * v;
            best = max(best, c);
        }
        CHECK(mostOnCircle(p) == best);
    }
    vector<pair<ll, ll>> p;
    for (int i = 0; i < 3000; i++) p.push_back({rnd(-1000000, 1000000), rnd(1, 1000000)});
    double t = now();
    CHECK(mostOnCircle(p) >= 2);
    cerr << "most on circle n=3000: " << now() - t << " s\n";
}

void manhattan() {
    for (int it = 0; it < 40000; it++) {
        int n = rnd(0, it % 100 == 0 ? 80 : 16);
        ll R = it % 9 == 0 ? 1000000000 : rnd(0, 12);
        vector<array<ll, 2>> a(n);
        vector<array<ll, 3>> b(n);
        vector<pair<ll, ll>> p(n);
        for (int i = 0; i < n; i++) {
            a[i] = {rnd(-R, R), rnd(-R, R)}, b[i] = {rnd(-R, R), rnd(-R, R), rnd(-R, R)};
            if (it % 3 == 0) while ((a[i][0] + a[i][1]) & 1) a[i] = {rnd(-R, R), rnd(-R, R)};
            p[i] = {a[i][0], a[i][1]};
        }
        auto d = [&](int i, int j) { return abs(p[i].first - p[j].first) + abs(p[i].second - p[j].second); };
        ll A = 0, B = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            A = max(A, d(i, j));
            B = max(B, abs(b[i][0] - b[j][0]) + abs(b[i][1] - b[j][1]) + abs(b[i][2] - b[j][2]));
        }
        CHECK(farthestManhattan(a) == A && farthestManhattan(b) == B);
        auto t = manhattanMST(p);
        CHECK((int)t.size() == max(n - 1, 0));
        ll sum = 0, want = 0;
        for (auto e : t) { CHECK(e.w == d(e.i, e.j)); sum += e.w; }
        vector<ll> best(n, LLONG_MAX);
        vector<bool> in(n);
        if (n) best[0] = 0;
        for (int k = 0; k < n; k++) {
            int v = -1;
            for (int i = 0; i < n; i++) if (!in[i] && (v < 0 || best[i] < best[v])) v = i;
            in[v] = true, want += best[v];
            for (int i = 0; i < n; i++) best[i] = min(best[i], d(v, i));
        }
        CHECK(sum == want);
    }
    vector<pair<ll, ll>> p(200000);
    for (auto& [x, y] : p) x = rnd(0, 1000000000), y = rnd(0, 1000000000);
    double t = now();
    CHECK(manhattanMST(p).size() == 199999);
    cerr << "Manhattan MST n=200000: " << now() - t << " s\n";
}

int main() { planes(); hulls(); inversions(); manhattan(); }
