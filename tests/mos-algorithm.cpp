#include "mos-algorithm/mo.hpp"
#include "mos-algorithm/distinct.hpp"
#include "mos-algorithm/mo_updates.hpp"
#include "mos-algorithm/rollback_mo.hpp"
#include "mos-algorithm/mo_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 5000; it++) {
        int n = 1 + rng() % 20, Q = rng() % 20, V = 1 + rng() % n;
        if (it % 50 == 0) n = 0, V = 1;
        vector<int> a(n); for (auto& x : a) x = rng() % V;
        vector<MoQuery> qs; vector<TimedQuery> tq; vector<Change> ch; vector<int> want, far, timed;
        vector<int> cur = a;
        for (int k = 0; k < Q; k++) {
            int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            qs.push_back({l, r, k});
            want.push_back(set<int>(a.begin() + l, a.begin() + r).size());
            int f = 0; for (int i = l; i < r; i++) for (int j = i; j < r; j++) if (a[i] == a[j]) f = max(f, j - i);
            far.push_back(f);
            while (n && rng() % 2) { ch.push_back({(int)(rng() % n), (int)(rng() % V)}); cur[ch.back().pos] = ch.back().value; }
            tq.push_back({l, r, (int)ch.size(), k});
            timed.push_back(set<int>(cur.begin() + l, cur.begin() + r).size());
        }
        CHECK(distinctInRanges(a, qs) == want);
        CHECK(farthestEqual(a, qs) == far);
        CHECK(distinctWithUpdates(a, tq, ch, V) == timed);
        if (!n) continue;
        vector<vector<int>> g(n); vector<int> par(n, -1);
        for (int i = 1; i < n; i++) { par[i] = rng() % 3 ? rng() % i : i - 1; g[i].push_back(par[i]); g[par[i]].push_back(i); }
        vector<pair<int, int>> paths; want.clear();
        for (int k = 0; k < Q; k++) {
            int u = rng() % n, v = rng() % n; paths.push_back({u, v});
            set<int> up, s; for (int x = u; x != -1; x = par[x]) up.insert(x);
            int w = v; while (!up.count(w)) { s.insert(a[w]); w = par[w]; }
            for (int x = u; x != w; x = par[x]) s.insert(a[x]);
            s.insert(a[w]); want.push_back(s.size());
        }
        CHECK(PathDistinct(g, a).solve(paths) == want);
    }
    auto lap = [t = now()](const char* s) mutable { cerr << s << " " << now() - t << "\n"; t = now(); };
    double t0 = now(); int n = 200000; vector<int> a(n); for (auto& x : a) x = rng() % n;
    vector<MoQuery> qs; vector<TimedQuery> tq; vector<Change> ch; vector<pair<int, int>> paths;
    for (int i = 0; i < n; i++) {
        int l = rng() % n, r = rng() % (n + 1); if (l > r) swap(l, r);
        qs.push_back({l, r, i}); paths.push_back({l, min(r, n - 1)});
        if (i < 50000) { ch.push_back({(int)(rng() % 100000), (int)(rng() % n)}); int x = rng() % 100000, y = rng() % 100000; tq.push_back({min(x, y), max(x, y), i + 1, i}); }
    }
    auto d1 = distinctInRanges(a, qs); lap("mo");
    farthestEqual(a, qs); lap("rollback");
    distinctWithUpdates(vector<int>(a.begin(), a.begin() + 100000), tq, ch, n); lap("updates");
    // four long arms from the root: deep, but within a default 8 MB stack
    vector<vector<int>> g(n); for (int i = 1; i < n; i++) { int p = max(0, i - 4); g[i].push_back(p), g[p].push_back(i); }
    auto d2 = PathDistinct(g, a).solve(paths); lap("tree");
    for (int i = 0; i < 50; i++) {
        set<int> s; auto [u, v] = paths[i];
        while (u != v) { int& x = u > v ? u : v; s.insert(a[x]); x = max(0, x - 4); }
        s.insert(a[u]); CHECK(d2[i] == (int)s.size());
        CHECK(d1[i] == (int)set<int>(a.begin() + qs[i].l, a.begin() + qs[i].r).size());
    }
    CHECK(now() - t0 < 18);
}
