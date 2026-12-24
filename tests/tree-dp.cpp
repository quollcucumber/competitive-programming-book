#include "tree-dp/independent_set.hpp"
#include "tree-dp/best_path.hpp"
#include "tree-dp/tree_knapsack.hpp"
#include "tree-dp/distance_sums.hpp"
#include "tree-dp/reroot.hpp"
#include <sys/resource.h>
#include <unistd.h>
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
typedef vector<vector<int>> Graph;
mt19937_64 rng(20261224);
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); }

// kind 0: random parents, 1: path, 2: star, 3: long and thin, 4: caterpillar, 5: binary
Graph randomTree(int n, int kind, vector<array<int, 2>>* edges = nullptr) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), rng);
    Graph g(n);
    vector<array<int, 2>> e;
    for (int i = 1; i < n; i++) {
        int p = kind == 1 ? i - 1 : kind == 2 ? 0 : kind == 3 ? rnd(max(0, i - 3), i - 1)
              : kind == 4 ? (i % 2 ? max(0, i - 2) : i - 1) : kind == 5 ? (i - 1) / 2 : rnd(0, i - 1);
        e.push_back({name[i], name[p]});
    }
    shuffle(e.begin(), e.end(), rng);
    for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
    if (edges) *edges = e;
    return g;
}

// All pairs distances and the next step nxt[u][v] from u towards v, by BFS from everywhere.
struct Slow {
    int n; Graph d, nxt;
    Slow(const Graph& g) : n(g.size()), d(n, vector<int>(n, -1)), nxt(n, vector<int>(n, -1)) {
        for (int s = 0; s < n; s++) {
            vector<int> q{s};
            d[s][s] = 0, nxt[s][s] = s;
            for (int i = 0; i < (int)q.size(); i++) for (int w : g[q[i]]) if (d[s][w] < 0)
                d[s][w] = d[s][q[i]] + 1, nxt[w][s] = q[i], q.push_back(w);
        }
    }
    vector<int> path(int u, int v) const {
        vector<int> p{u};
        while (u != v) p.push_back(u = nxt[u][v]);
        return p;
    }
    bool above(int root, int a, int v) const { return d[root][a] + d[a][v] == d[root][v]; }
    int lca(int root, int u, int v) const {
        for (int x : path(u, root)) if (above(root, x, v)) return x;
        return -1;
    }
    vector<int> subtree(int root, int v) const {
        vector<int> s;
        for (int x = 0; x < n; x++) if (above(root, v, x)) s.push_back(x);
        return s;
    }
};
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main(int, char** argv) {
    // Paths of 200000 vertices recurse deeply. Judges raise the 8 MB default stack, so do the same.
    rlimit rl;
    getrlimit(RLIMIT_STACK, &rl);
    if (rl.rlim_cur != RLIM_INFINITY && rl.rlim_cur < (512u << 20)) {
        rl.rlim_cur = 512u << 20;
        if (setrlimit(RLIMIT_STACK, &rl) == 0) execv("/proc/self/exe", argv);
    }
    const ll MOD = 1000000007;
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 10);
        vector<array<int, 2>> e;
        Graph g = randomTree(n, it % 6, &e);
        Slow s(g);
        vector<ll> val(n);
        for (auto& x : val) x = rnd(-6, 12);
        map<pair<int, int>, ll> w;
        vector<vector<pair<int, ll>>> wg(n);
        for (auto [a, b] : e) {
            ll x = rnd(-6, 6);
            w[{a, b}] = w[{b, a}] = x;
            wg[a].push_back({b, x}), wg[b].push_back({a, x});
        }
        ll ind = 0, path = 0;
        vector<ll> knap(n + 1, LLONG_MIN), connected(n, 0);
        knap[0] = 0;
        for (int m = 1; m < 1 << n; m++) {
            ll tot = 0; bool free = true, closed = true; int inner = 0;
            for (int v = 0; v < n; v++) if (m >> v & 1) {
                tot += val[v];
                if (v != 0 && !(m >> s.nxt[v][0] & 1)) closed = false;
            }
            for (auto [a, b] : e) if ((m >> a & 1) && (m >> b & 1)) free = false, inner++;
            int k = __builtin_popcount(m);
            if (free) ind = max(ind, tot);
            if (closed) knap[k] = max(knap[k], tot);
            if (inner == k - 1) for (int v = 0; v < n; v++) if (m >> v & 1) connected[v]++;
        }
        CHECK(maxIndependentSet(g, val) == ind);
        int limit = rnd(0, n + 1);
        TreeKnapsack tk{g, val, limit};
        auto f = tk.solve(0, -1);
        CHECK((int)f.size() == min(n, limit) + 1);
        for (int k = 0; k < (int)f.size(); k++) CHECK(f[k] == knap[k]);
        vector<ll> far(n), dsum(n), pathsFrom(n);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            auto p = s.path(u, v);
            ll c = 0;
            for (int i = 0; i + 1 < (int)p.size(); i++) c += w[{p[i], p[i + 1]}];
            path = max(path, c);
            far[u] = max(far[u], (ll)s.d[u][v]), dsum[u] += s.d[u][v];
        }
        CHECK(bestPath(wg) == path);
        CHECK(distanceSums(g) == dsum);
        CHECK(reroot(g, 0LL, [](ll a, ll b) { return max(a, b); },
                     [](ll x, int, int) { return x + 1; }) == far);
        CHECK(reroot(g, 1LL, [&](ll a, ll b) { return a * b % MOD; },
                     [](ll x, int, int) { return x + 1; }) == connected);
    }
    for (int kind = 0; kind < 6; kind++) {
        int n = 200000;
        Graph g = randomTree(n, kind);
        vector<vector<pair<int, ll>>> wg(n);
        for (int v = 0; v < n; v++) for (int x : g[v]) wg[v].push_back({x, 1000000000});
        vector<ll> val(n, 1000000000);
        double t0 = now();
        CHECK(maxIndependentSet(g, val) >= n / 2 * 1000000000LL);
        CHECK(bestPath(wg) >= 1000000000);
        auto d = distanceSums(g);
        auto r = reroot(g, 1LL, [&](ll a, ll b) { return a * b % MOD; },
                        [](ll x, int, int) { return x + 1; });
        CHECK(r.size() == d.size());
        double t1 = now();
        TreeKnapsack small{g, val, 100};
        CHECK(small.solve(0, -1).back() == 100 * 1000000000LL);
        double t2 = now();
        Graph h = randomTree(5000, kind);
        TreeKnapsack full{h, val, 5000};
        CHECK(full.solve(0, -1).back() == 5000 * 1000000000LL);
        cerr << "big kind " << kind << ": " << t1 - t0 << " s, limit 100: " << t2 - t1
             << " s, n=5000 full: " << now() - t2 << " s\n";
        CHECK(now() - t0 < 6);
    }
}
