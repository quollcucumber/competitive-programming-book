#include "small-to-large/distinct_colours.hpp"
#include "small-to-large/pairs_with_sum.hpp"
#include "small-to-large/sack.hpp"
#include "small-to-large/by_depth.hpp"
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

vector<ll> equalPairs(const Graph& g, const vector<int>& col, ll* calls = nullptr) {
    vector<ll> res(g.size()), cnt(g.size() + 1, 0);
    ll pairs = 0, ops = 0;
    Sack(g, 0, [&](int v) { pairs += cnt[col[v]]++; ops++; },
         [&](int v) { pairs -= --cnt[col[v]]; ops++; }, [&](int v) { res[v] = pairs; });
    if (calls) *calls = ops;
    return res;
}

int main(int, char** argv) {
    // Paths of 200000 vertices recurse deeply. Judges raise the 8 MB default stack, so do the same.
    rlimit rl;
    getrlimit(RLIMIT_STACK, &rl);
    if (rl.rlim_cur != RLIM_INFINITY && rl.rlim_cur < (512u << 20)) {
        rl.rlim_cur = 512u << 20;
        if (setrlimit(RLIMIT_STACK, &rl) == 0) execv("/proc/self/exe", argv);
    }
    for (int it = 0; it < 10000; it++) {
        int n = rnd(1, 13);
        Graph g = randomTree(n, it % 6);
        Slow s(g);
        vector<int> col(n);
        for (auto& c : col) c = rnd(0, rnd(0, n - 1));
        vector<ll> val(n);
        for (auto& x : val) x = rnd(-3, 3);
        ll target = rnd(-4, 4);
        vector<int> distinct(n), lonely(n);
        vector<ll> pairs(n, 0), atLca(n, 0);
        for (int v = 0; v < n; v++) {
            auto sub = s.subtree(0, v);
            set<int> c;
            map<int, int> level;
            for (int x : sub) {
                c.insert(col[x]), level[s.d[v][x]]++;
                for (int y : sub) if (x < y && col[x] == col[y]) pairs[v]++;
            }
            distinct[v] = c.size();
            for (auto [d, k] : level) lonely[v] += k == 1;
        }
        for (int x = 0; x < n; x++) for (int y = x + 1; y < n; y++)
            if (val[x] + val[y] == target) atLca[s.lca(0, x, y)]++;
        CHECK(SubtreeColours(g, col).result == distinct);
        CHECK(PairsAtLca(g, val, target).result == atLca);
        CHECK(LonelyLevels(g).result == lonely);
        CHECK(equalPairs(g, col) == pairs);
    }
    for (int kind = 0; kind < 6; kind++) {
        int n = 200000;
        Graph g = randomTree(n, kind);
        vector<int> col(n);
        vector<ll> val(n);
        for (int v = 0; v < n; v++) col[v] = v, val[v] = rnd(-1000000000, 1000000000);
        double t0 = now();
        CHECK(SubtreeColours(g, col).result[0] == n);
        double t1 = now();
        PairsAtLca p(g, val, 0);
        double t2 = now();
        LonelyLevels l(g);
        double t3 = now();
        ll calls;
        equalPairs(g, col, &calls);
        cerr << "big kind " << kind << ": sets " << t1 - t0 << " s, maps " << t2 - t1
             << " s, depth " << t3 - t2 << " s, sack " << now() - t3 << " s, " << calls << " calls\n";
        CHECK(calls <= 2LL * n * 18 && now() - t0 < 6);
    }
}
