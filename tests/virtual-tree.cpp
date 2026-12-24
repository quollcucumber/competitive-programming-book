#include "virtual-tree/virtual_tree.hpp"
#include "virtual-tree/stack_build.hpp"
#include "virtual-tree/meeting_cost.hpp"
#include "virtual-tree/cut_keys.hpp"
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

int main() {
    const ll INF = 1e18;
    for (int it = 0; it < 12000; it++) {
        int n = rnd(1, 11), root = rnd(0, n - 1);
        vector<array<int, 2>> e;
        Graph g = randomTree(n, it % 6, &e);
        Slow s(g);
        DfsLca t(g, root);
        map<pair<int, int>, ll> len;
        for (auto [a, b] : e) len[{a, b}] = len[{b, a}] = rnd(0, 9);
        auto dist = [&](int u, int v) {
            ll d = 0;
            auto p = s.path(u, v);
            for (int i = 0; i + 1 < (int)p.size(); i++) d += len[{p[i], p[i + 1]}];
            return d;
        };
        vector<ll> depth(n), cheapest(n, INF);
        for (int v = 0; v < n; v++) {
            depth[v] = dist(root, v);
            auto p = s.path(v, root);
            for (int i = 0; i + 1 < (int)p.size(); i++) cheapest[v] = min(cheapest[v], len[{p[i], p[i + 1]}]);
        }
        KeyCutter cutter(t, cheapest);
        for (int q = 0; q < 4; q++) {
            vector<int> keys;
            for (int v = 0; v < n; v++) if (rnd(0, 2) == 0) keys.push_back(v);
            if (keys.empty()) keys.push_back(rnd(0, n - 1));
            shuffle(keys.begin(), keys.end(), rng);
            set<int> want;
            for (int a : keys) for (int b : keys) want.insert(s.lca(root, a, b));
            CHECK(want.size() <= 2 * keys.size() - 1);
            map<int, int> par;  // nearest wanted proper ancestor
            for (int v : want) {
                par[v] = -1;
                for (int x : s.path(v, root)) if (x != v && want.count(x)) { par[v] = x; break; }
            }
            VirtualTree vt = buildBySorting(t, keys);
            CHECK(set<int>(vt.vertex.begin(), vt.vertex.end()) == want && vt.vertex.size() == want.size());
            CHECK(vt.parent[0] == -1);
            for (int i = 0; i < (int)want.size(); i++) {
                CHECK(vt.parent[i] < i);
                CHECK(par[vt.vertex[i]] == (i ? vt.vertex[vt.parent[i]] : -1));
            }
            vector<pair<int, int>> edges;
            int top = buildWithStack(t, keys, edges);
            CHECK(top == vt.vertex[0] && edges.size() + 1 == want.size());
            set<int> done;
            for (auto [p, c] : edges) {
                CHECK(par[c] == p && !done.count(p) && done.insert(c).second);
            }
            ll best = INF;
            for (int x = 0; x < n; x++) {
                ll c = 0;
                for (int k : keys) c += dist(x, k);
                best = min(best, c);
            }
            CHECK(meetingCost(t, depth, keys) == best);
            if (q < 2 && n <= 9) {
                ll cut = INF;
                for (int m = 0; m < 1 << (n - 1); m++) {
                    set<pair<int, int>> gone;
                    ll c = 0;
                    for (int i = 0; i < n - 1; i++) if (m >> i & 1) {
                        auto [a, b] = e[i];
                        gone.insert({a, b}), gone.insert({b, a}), c += len[{a, b}];
                    }
                    bool ok = true;
                    for (int k : keys) {
                        auto p = s.path(k, root);
                        bool cutHere = false;
                        for (int i = 0; i + 1 < (int)p.size(); i++) cutHere |= gone.count({p[i], p[i + 1]});
                        ok &= cutHere;
                    }
                    if (ok) cut = min(cut, c);
                }
                CHECK(cutter.solve(keys) == cut);
            }
        }
    }
    for (int kind = 0; kind < 6; kind++) {
        int n = 200000;
        Graph g = randomTree(n, kind);
        DfsLca t(g, 0);
        vector<ll> depth(n, 0), cheapest(n, INF);
        vector<int> par(n, -1), order{0};
        for (int i = 0; i < n; i++) for (int w : g[order[i]]) if (w != par[order[i]]) {
            ll x = rnd(1, 1000000000);
            par[w] = order[i], order.push_back(w);
            depth[w] = depth[order[i]] + x, cheapest[w] = min(cheapest[order[i]], x);
        }
        double t0 = now();
        KeyCutter cutter(t, cheapest);
        ll sum = 0;
        for (int size : {1, 2, 10, 1000, n}) {  // total number of keys n for each size
            vector<int> all(n);
            iota(all.begin(), all.end(), 0);
            shuffle(all.begin(), all.end(), rng);
            for (int i = 0; i + size <= n; i += size) {
                vector<int> keys(all.begin() + i, all.begin() + i + size);
                sum += meetingCost(t, depth, keys) % 1000 + cutter.solve(keys) % 1000;
            }
        }
        CHECK(sum > 0);
        cerr << "big kind " << kind << ": " << now() - t0 << " s for 5 rounds of n keys\n";
        CHECK(now() - t0 < 6);
    }
}
