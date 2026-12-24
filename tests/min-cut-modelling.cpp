#include "min-cut-modelling/closure.hpp"
#include "min-cut-modelling/disjoint_paths.hpp"
#include "min-cut-modelling/grid.hpp"
#include "min-cut-modelling/two_choice.hpp"
#include "min-cut-modelling/many_choice.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 6000; it++) {
        {   int n = rng() % 9;
            vector<ll> p(n);
            for (auto& x : p) x = (int)(rng() % 21) - 10;
            vector<pair<int, int>> needs;
            for (int k = n ? rng() % 12 : 0; k--; ) needs.push_back({rng() % n, rng() % n});
            auto value = [&](int mask) -> ll {
                for (auto [a, b] : needs) if ((mask >> a & 1) && !(mask >> b & 1)) return -1000000;
                ll s = 0;
                for (int i = 0; i < n; i++) if (mask >> i & 1) s += p[i];
                return s;
            };
            ll best = 0; int got = 0;
            for (int mask = 0; mask < 1 << n; mask++) best = max(best, value(mask));
            auto [b, ch] = bestClosure(p, needs);
            for (int i = 0; i < n; i++) got |= ch[i] << i;
            CHECK(b == best && value(got) == best);
        }
        {   int n = 2 + rng() % 5, m = rng() % 11, s = rng() % n, t = (s + 1 + rng() % (n - 1)) % n;
            vector<pair<int, int>> es(m);
            for (auto& e : es) e = {rng() % n, rng() % n};
            // brute force: remember all simple paths as (vertex mask, edge mask), then pack them
            vector<pair<int, int>> all;
            function<void(int, int, int)> go = [&](int v, int vm, int em) {
                if (v == t) { all.push_back({vm & ~(1 << s) & ~(1 << t), em}); return; }
                for (int k = 0; k < m; k++) if (es[k].first == v && !(vm >> es[k].second & 1))
                    go(es[k].second, vm | 1 << es[k].second, em | 1 << k);
            };
            go(s, 1 << s, 0);
            function<int(size_t, int, int)> pack = [&](size_t i, int vm, int em) -> int {
                if (i == all.size()) return 0;
                int r = pack(i + 1, vm, em);
                if (!(vm & all[i].first) && !(em & all[i].second))
                    r = max(r, 1 + pack(i + 1, vm | all[i].first, em | all[i].second));
                return r;
            };
            auto paths = disjointPaths(n, es, s, t);
            if (all.size() <= 16) CHECK((int)paths.size() == pack(0, 0, 0));
            vector<int> used(n, 0);
            map<pair<int, int>, int> cnt;
            for (auto& e : es) cnt[e]++;
            for (auto& p : paths) {
                CHECK(p.front() == s && p.back() == t);
                for (size_t i = 0; i + 1 < p.size(); i++) { pair<int, int> e(p[i], p[i + 1]); CHECK(--cnt[e] >= 0); }
                for (size_t i = 1; i + 1 < p.size(); i++) CHECK(!used[p[i]]++);
            }
        }
        {   int R = rng() % 4, C = 1 + rng() % 3;
            vector<vector<ll>> w(R, vector<ll>(C));
            for (auto& r : w) for (auto& x : r) x = rng() % 10;
            ll best = 0;
            for (int mask = 0; mask < 1 << (R * C); mask++) {
                ll s = 0; bool ok = true;
                for (int i = 0; i < R * C; i++) if (mask >> i & 1) {
                    s += w[i / C][i % C];
                    if (i % C + 1 < C && (mask >> (i + 1) & 1)) ok = false;
                    if (i + C < R * C && (mask >> (i + C) & 1)) ok = false;
                }
                if (ok) best = max(best, s);
            }
            CHECK(best == bestIndependentCells(w));
        }
        {   int n = 1 + rng() % 7;
            auto rnd = [&]() { return (ll)(rng() % 21) - 10; };
            TwoChoice tc(n);
            vector<array<ll, 2>> one(n);
            for (int i = 0; i < n; i++) { one[i] = {rnd(), rnd()}; tc.single(i, one[i][0], one[i][1]); }
            struct Pr { int i, j; ll c[2][2]; };
            vector<Pr> ps;
            for (int k = rng() % 8; k-- && n > 1; ) {
                Pr p; p.i = rng() % n; p.j = (p.i + 1 + rng() % (n - 1)) % n;
                for (auto& r : p.c) for (ll& x : r) x = rnd();
                if (p.c[0][0] + p.c[1][1] > p.c[0][1] + p.c[1][0]) { swap(p.c[0][0], p.c[0][1]); swap(p.c[1][0], p.c[1][1]); }
                ps.push_back(p);
                tc.pairCost(p.i, p.j, p.c[0][0], p.c[0][1], p.c[1][0], p.c[1][1]);
            }
            auto value = [&](int mask) {
                ll s = 0;
                for (int i = 0; i < n; i++) s += one[i][mask >> i & 1];
                for (auto& p : ps) s += p.c[mask >> p.i & 1][mask >> p.j & 1];
                return s;
            };
            ll best = LLONG_MAX; int got = 0;
            for (int mask = 0; mask < 1 << n; mask++) best = min(best, value(mask));
            auto [b, x] = tc.solve();
            for (int i = 0; i < n; i++) got |= x[i] << i;
            CHECK(b == best && value(got) == best);
        }
        {   int n = 1 + rng() % 4, k = 1 + rng() % 4;
            vector<vector<ll>> c(n, vector<ll>(k));
            for (auto& r : c) for (auto& x : r) x = (int)(rng() % 21) - 10;
            vector<Gap> gaps;
            for (int q = rng() % 6; q--; ) gaps.push_back({(int)(rng() % n), (int)(rng() % n), (ll)(rng() % 6)});
            ll best = LLONG_MAX; int total = 1;
            for (int i = 0; i < n; i++) total *= k;
            for (int code = 0; code < total; code++) {
                vector<int> x(n); int y = code; ll s = 0;
                for (int i = 0; i < n; i++) { x[i] = y % k; y /= k; s += c[i][x[i]]; }
                for (auto& g : gaps) s += g.w * max(0, x[g.i] - x[g.j]);
                best = min(best, s);
            }
            CHECK(best == bestLevels(c, gaps));
        }
    }
    CHECK(bestLevels({}, {}) == 0);
    {   // 150 x 150 grid, a closure with 20000 items, 100 variables with 50 levels
        vector<vector<ll>> w(150, vector<ll>(150));
        for (auto& r : w) for (auto& x : r) x = rng() % 1000000000;
        CHECK(bestIndependentCells(w) > 0);
        int n = 20000; vector<ll> p(n); vector<pair<int, int>> needs;
        for (auto& x : p) x = (ll)(rng() % 2000001) - 1000000;
        for (int k = 0; k < 40000; k++) { int a = rng() % n, b = rng() % n; if (a < b) needs.push_back({a, b}); }
        CHECK(bestClosure(p, needs).first >= 0);
        vector<vector<ll>> c(100, vector<ll>(50));
        for (auto& r : c) for (auto& x : r) x = rng() % 1000;
        vector<Gap> g;
        for (int i = 0; i < 200; i++) g.push_back({(int)(rng() % 100), (int)(rng() % 100), (ll)(rng() % 30)});
        CHECK(bestLevels(c, g) >= 0);
    }
}
