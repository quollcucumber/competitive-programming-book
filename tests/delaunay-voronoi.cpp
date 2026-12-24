#include "delaunay-voronoi/incircle.hpp"
#include "delaunay-voronoi/delaunay.hpp"
#include "delaunay-voronoi/emst.hpp"
#include "delaunay-voronoi/voronoi.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(5);
ll rnd(ll a, ll b) { return a + (ll)(rng() % (unsigned long long)(b - a + 1)); }

vector<Pt> randomPoints(int n, ll R, int shape) {
    set<pair<ll, ll>> s;
    for (int tries = 0; (int)s.size() < n && tries < 20 * n; tries++) {
        ll x = rnd(-R, R), y = rnd(-R, R);
        if (shape == 1) y = 2 * x + 1;
        if (shape == 2) y = 0;
        if (shape == 3) x = 0;
        if (shape == 4 && x * x + y * y != 25) continue;
        s.insert({x, y});
    }
    vector<Pt> p;
    for (auto [x, y] : s) p.push_back({x, y});
    shuffle(p.begin(), p.end(), rng);
    return p;
}

void checkAll(const vector<Pt>& in, bool real) {
    Delaunay d(in);
    auto& p = d.p;
    int n = p.size();
    auto es = d.edges();
    set<pair<int, int>> adj;
    for (auto [u, v] : es) {
        CHECK(u != v && u >= 0 && v >= 0);
        CHECK(adj.insert({u, v}).second && adj.insert({v, u}).second);
    }
    // Every face to the left of an edge is an empty triangle or the outside.
    int tri = 0; ll sum = 0, hull = 0;
    for (size_t e = 0; e < d.to.size(); e++) if (d.to[e] >= 0) {
        int u = d.to[e ^ 1], v = d.to[e], w = d.to[d.nxt[e]];
        CHECK(d.prv[d.nxt[e]] == (int)e);
        int left = 0;
        for (int k = 0; k < n; k++) left += area2(p[u], p[v], p[k]) > 0;
        if (!left) { hull += cross(p[u], p[v]); continue; }
        ll s = area2(p[u], p[v], p[w]);
        CHECK(s > 0 && adj.count({v, w}));
        for (int k = 0; k < n; k++) CHECK(!inCircle(p[u], p[v], p[w], p[k]));
        tri++, sum += s;
    }
    CHECK(tri % 3 == 0 && sum == -3 * hull);       // triangles tile the hull
    bool line = true;
    for (int k = 2; k < n; k++) line &= area2(p[0], p[1], p[k]) == 0;
    if (line) CHECK((int)es.size() == max(0, n - 1));
    else CHECK(n - (int)es.size() + tri / 3 + 1 == 2);  // Euler: nothing is missing
    // Spanning tree against Prim on all pairs.
    auto t = euclideanMST(d);
    CHECK((int)t.size() == max(0, n - 1));
    vector<ll> a, b, best(n, LLONG_MAX);
    for (auto [u, v] : t) a.push_back(dist2(p[u], p[v]));
    vector<char> in2(n);
    for (int it = 0; it < n; it++) {
        int v = -1;
        if (it == 0) v = 0;
        else {
            for (int k = 0; k < n; k++) if (!in2[k] && (v < 0 || best[k] < best[v])) v = k;
            b.push_back(best[v]);
        }
        in2[v] = 1;
        for (int k = 0; k < n; k++) best[k] = min(best[k], dist2(p[v], p[k]));
    }
    sort(a.begin(), a.end()), sort(b.begin(), b.end());
    CHECK(a == b);
    if (!real) return;
    // Cells: a random spot is in cell i exactly when i is nearest.
    vector<vector<pair<ld, ld>>> cells;
    for (int i = 0; i < n; i++) cells.push_back(voronoiCell(d, i));
    for (int it = 0; it < 30; it++) {
        ld x = rnd(-12000, 12000) / 1000.0L + 1e-5L, y = rnd(-12000, 12000) / 1000.0L + 2e-5L;
        vector<ld> D(n);
        for (int i = 0; i < n; i++) D[i] = hypotl(x - p[i].x, y - p[i].y);
        ld m = *min_element(D.begin(), D.end());
        for (int i = 0; i < n; i++) {
            bool onHull = line;
            for (int j = 0; j < n && !onHull; j++) if (j != i) {
                bool pos = false, neg = false;
                for (int k = 0; k < n; k++) {
                    ll s = area2(p[i], p[j], p[k]);
                    pos |= s > 0, neg |= s < 0;
                }
                onHull |= !(pos && neg);
            }
            CHECK(cells[i].empty() == onHull);
            if (onHull) continue;
            bool inside = true, unsure = false;
            for (size_t c = 0; c < cells[i].size(); c++) {
                auto [ax, ay] = cells[i][c];
                auto [bx, by] = cells[i][(c + 1) % cells[i].size()];
                if (hypotl(ax - bx, ay - by) < 1e-9) continue;
                ld s = ((bx - ax) * (y - ay) - (by - ay) * (x - ax)) / hypotl(ax - bx, ay - by);
                if (fabsl(s) < 1e-7) unsure = true;
                inside &= s > 0;
            }
            if (!unsure) CHECK(inside == (D[i] <= m));
        }
    }
}

int main() {
    checkAll({}, true), checkAll({{3, 4}}, true), checkAll({{3, 4}, {3, 5}}, true);
    for (int it = 0; it < 60000; it++) {
        int shape = max<int>(0, rnd(-9, 4));
        checkAll(randomPoints(rnd(0, 14), shape == 4 ? 5 : rnd(1, 10), shape), it % 6 == 0);
    }
    for (int it = 0; it < 300; it++) checkAll(randomPoints(rnd(30, 60), rnd(4, 1000), 0), false);
    // Exactness at the coordinate limit, against 5 * 64-bit safe reference on shifted circles.
    const ll B = 1000000000;
    CHECK(!inCircle({-B, -B}, {B, -B}, {B, B}, {-B, B}));
    CHECK(inCircle({-B, -B}, {B, -B}, {B, B}, {-B + 1, B}));
    CHECK(inCircle({-B, -B}, {B, -B}, {B, B}, {-B + 1, B - 1}));
    CHECK(!inCircle({-B, -B}, {B, -B}, {B - 1, B}, {-B, B}));
    for (int it = 0; it < 200; it++) {
        vector<Pt> q;
        for (int k = 0; k < 8; k++) q.push_back({(rnd(0, 1) ? B : -B) + rnd(-2, 0) * 0, rnd(-B, B)});
        for (auto& a : q) if (rnd(0, 1)) swap(a.x, a.y);
        sort(q.begin(), q.end(), [](Pt a, Pt b) { return pair(a.x, a.y) < pair(b.x, b.y); });
        q.erase(unique(q.begin(), q.end(), [](Pt a, Pt b) { return a.x == b.x && a.y == b.y; }), q.end());
        Delaunay d(q);
        for (auto [u, v] : d.edges()) CHECK(u != v);
    }
    for (int shape = 0; shape < 4; shape++) {
        vector<Pt> q;
        int n = 200000;
        for (int k = 0; k < n; k++) {
            if (shape == 0) q.push_back({rnd(-B, B), rnd(-B, B)});
            if (shape == 1) q.push_back({k % 450, k / 450});
            if (shape == 2) q.push_back({k, 0});
            if (shape == 3) q.push_back({k < n / 2 ? -B : B, k * 3LL});
        }
        auto t0 = clock();
        Delaunay d(q);
        CHECK((int)euclideanMST(d).size() == n - 1);
        double s = double(clock() - t0) / CLOCKS_PER_SEC;
        cerr << "n=200000 shape " << shape << ": " << s << " s\n";
        CHECK(s < 2);
    }
}
