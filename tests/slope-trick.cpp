#include "slope-trick/slope_trick.hpp"
#include "slope-trick/monotone_fit.hpp"
#include "slope-trick/step_fit.hpp"
#include "slope-trick/tree_fit.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;
const int B = 60;                      // functions are tabulated on [-B, B]
using Tab = map<ll, ll>;

ll at(SlopeTrick f, ll x) {
    ll s = f.low;
    for (; !f.L.empty(); f.L.pop()) s += max(0LL, f.left() - x);
    for (; !f.R.empty(); f.R.pop()) s += max(0LL, x - f.right());
    return s;
}
int main() {
    mt19937 rng(9);
    auto rnd = [&](int lo, int hi) { return (ll)(rng() % (hi - lo + 1)) + lo; };
    for (int it = 0; it < 4000; it++) {
        SlopeTrick f[2];
        vector<Tab> t(2);
        for (auto& m : t) for (int x = -B; x <= B; x++) m[x] = 0;
        int ops = rnd(0, 12), edge = B;          // values inside [-edge, edge] are exact
        for (int o = 0; o < ops; o++) {
            int w = rnd(0, 1), kind = rnd(0, 6);
            ll a = rnd(-8, 8), lo = rnd(-2, 2), hi = lo + rnd(0, 2);
            Tab old = t[w];
            for (int x = -B; x <= B; x++) {
                ll& v = t[w][x];
                if (kind == 0) v += llabs(x - a);
                if (kind == 1) v += max(0LL, x - a);
                if (kind == 2) v += max(0LL, a - x);
                if (kind == 3 && x > -B) v = min(v, t[w][x - 1]);
                if (kind == 5) {
                    v = (ll)1e14;                 // no y in the table
                    for (ll y = max<ll>(-B, x - hi); y <= min<ll>(B, x - lo); y++) v = min(v, old[y]);
                }
                if (kind == 6) v += t[!w][x];
            }
            if (kind == 4) for (int x = B - 1; x >= -B; x--) t[w][x] = min(t[w][x], t[w][x + 1]);
            if (kind == 0) f[w].addAbs(a);
            if (kind == 1) f[w].addRising(a);
            if (kind == 2) f[w].addFalling(a);
            if (kind == 3) f[w].prefixMin();
            if (kind == 4) f[w].suffixMin();
            if (kind == 5) f[w].window(lo, hi), edge -= 4;
            if (kind == 6) {
                f[w].add(f[!w]), f[!w] = SlopeTrick();
                for (auto& p : t[!w]) p.second = 0;
            }
            CHECK(f[w].left() <= f[w].right());
        }
        for (int w = 0; w < 2; w++) for (int x = -min(edge, 45); x <= min(edge, 45); x++)
            if (abs(x) <= edge) CHECK(at(f[w], x) == t[w][x]);
        // Allowing a step d at price c * |d - s| keeps the c innermost breakpoints per side.
        int c = rnd(0, 3), s = rnd(-3, 3);
        SlopeTrick g, h = f[0];
        g.low = h.low;
        for (int i = 0; i < c && !h.L.empty(); i++, h.L.pop()) g.L.push(h.left() + s);
        for (int i = 0; i < c && !h.R.empty(); i++, h.R.pop()) g.R.push(h.right() + s);
        for (int x = -10; x <= 10; x++) {
            ll best = LLONG_MAX;
            for (int y = -90; y <= 90; y++) best = min(best, at(f[0], y) + c * llabs(x - y - s));
            if (it % 8 == 0) CHECK(at(g, x) == best);
        }
    }
    CHECK(monotoneFit({}).first == 0);
    CHECK(stepFit({}, 0, 1).first == 0);
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 7), mx = rnd(1, 9);
        vector<ll> a(n);
        for (auto& v : a) v = rnd(-mx, mx);
        ll lo = rnd(-3, 3), hi = lo + rnd(0, 3);
        auto slow = [&](ll l, ll h) {
            const int W = 40;
            vector<ll> d(2 * W + 1, 0);
            for (int i = 0; i < n; i++) {
                vector<ll> e(2 * W + 1, LLONG_MAX / 2);
                for (int x = 0; x <= 2 * W; x++) {
                    if (i == 0) e[x] = 0;
                    else for (ll y = max(0LL, x - h); y <= min<ll>(2 * W, x - l); y++) e[x] = min(e[x], d[y]);
                    e[x] += llabs(x - W - a[i]);
                }
                d = e;
            }
            return *min_element(d.begin(), d.end());
        };
        auto cost = [&](const vector<ll>& b) {
            ll s = 0;
            for (int i = 0; i < n; i++) s += llabs(a[i] - b[i]);
            return s;
        };
        auto [m, b] = monotoneFit(a);
        CHECK(m == slow(0, 100) && cost(b) == m && is_sorted(b.begin(), b.end()));
        auto [q, c] = stepFit(a, lo, hi);
        CHECK(q == slow(lo, hi) && cost(c) == q);
        for (int i = 1; i < n; i++) CHECK(lo <= c[i] - c[i - 1] && c[i] - c[i - 1] <= hi);

        vector<int> par(n, 0);
        for (int v = 1; v < n; v++) par[v] = rng() % v;
        vector<vector<ll>> F(n, vector<ll>(2 * mx + 1, 0));
        for (int v = n - 1; v >= 0; v--) {
            for (int x = 0; x <= 2 * mx; x++) F[v][x] += llabs(x - mx - a[v]);
            ll best = LLONG_MAX;
            for (int x = 0; x <= 2 * mx && v; x++) best = min(best, F[v][x]), F[par[v]][x] += best;
        }
        auto [r, d] = treeFit(par, a);
        CHECK(r == *min_element(F[0].begin(), F[0].end()) && cost(d) == r);
        for (int v = 1; v < n; v++) CHECK(d[v] <= d[par[v]]);
    }
    int n = 500000;
    vector<ll> a(n);
    vector<int> par(n, 0), path(n, 0);
    for (auto& v : a) v = rnd(-1000000000, 1000000000);
    for (int v = 1; v < n; v++) par[v] = rng() % v, path[v] = v - 1;
    CHECK(monotoneFit(a).first == stepFit(a, 0, 1000000000000LL).first);
    CHECK(treeFit(par, a).first > 0);
    vector<ll> back(a.rbegin(), a.rend());
    CHECK(treeFit(path, a).first == monotoneFit(back).first);
}
