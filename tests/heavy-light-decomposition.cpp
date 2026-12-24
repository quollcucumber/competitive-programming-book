#include "heavy-light-decomposition/hld.hpp"
#include "heavy-light-decomposition/path_max.hpp"
#include "heavy-light-decomposition/edge_sum.hpp"
#include "heavy-light-decomposition/ordered_path.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
mt19937 rng(7);

vector<vector<int>> randomTree(int n, int kind) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    if (kind < 4) shuffle(name.begin(), name.end(), rng);
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) {
        int p = kind == 0 ? i - 1 : kind == 1 ? 0 : kind == 2 ? max<int>(0, i - 1 - rng() % 3)
              : kind == 4 ? (i - 1) / 2 : rng() % i;
        adj[name[i]].push_back(name[p]);
        adj[name[p]].push_back(name[i]);
    }
    return adj;
}

int main() {
    for (int it = 0; it < 6000; it++) {
        int n = 1 + rng() % 12, root = rng() % n;
        auto adj = randomTree(n, rng() % 5);
        {
            HeavyLight h(adj, root);
            vector<int> par(n, -1), dep(n, 0);
            function<void(int)> dfs = [&](int v) {
                for (int c : adj[v]) if (c != par[v]) par[c] = v, dep[c] = dep[v] + 1, dfs(c);
            };
            dfs(root);
            auto above = [&](int a, int v) { while (v != -1 && v != a) v = par[v]; return v == a; };
            set<int> ps(h.pos.begin(), h.pos.end());
            CHECK((int)ps.size() == n && *ps.begin() == 0 && *ps.rbegin() == n - 1);
            for (int v = 0; v < n; v++) {
                auto [l, r] = h.subtree(v);
                for (int u = 0; u < n; u++) CHECK(above(v, u) == (l <= h.pos[u] && h.pos[u] < r));
                for (int k = 0; k <= n; k++) {
                    int a = v;
                    for (int j = 0; j < k && a != -1; j++) a = par[a];
                    CHECK(h.kthAncestor(v, k) == a);
                }
                int light = 0;
                for (int x = v; x != -1; x = h.parent[h.head[x]]) light++;
                CHECK((1 << (light - 1)) <= n);
                for (int u = 0; u < n; u++) {
                    int a = u;
                    while (!above(a, v)) a = par[a];
                    CHECK(h.lca(u, v) == a);
                }
            }
        }
        vector<ll> val(n);
        vector<string> str(n);
        for (int v = 0; v < n; v++) val[v] = (int)(rng() % 21) - 10, str[v] = string(1, 'a' + rng() % 26);
        TreeMax tm(adj, val);
        EdgeSums es(adj);
        auto cat = [](const string& a, const string& b) { return a + b; };
        OrderedPath<string, decltype(cat)> op(adj, str, cat, "");
        vector<int> par(n, -1);
        vector<ll> edge(n, 0);
        auto pathFrom = [&](int u, int v) {
            vector<int> pr(n, -2), q = {u};
            pr[u] = -1;
            for (int i = 0; i < (int)q.size(); i++) for (int c : adj[q[i]]) if (pr[c] == -2) pr[c] = q[i], q.push_back(c);
            vector<int> p;
            for (int x = v; x != -1; x = pr[x]) p.push_back(x);
            reverse(p.begin(), p.end());
            return p;
        };
        { vector<int> q = {0}; for (int i = 0; i < (int)q.size(); i++) for (int c : adj[q[i]]) if (c != par[q[i]]) par[c] = q[i], q.push_back(c); }
        for (int s = 0; s < 12; s++) {
            int v = rng() % n;
            val[v] = (int)(rng() % 41) - 20; tm.set(v, val[v]);
            str[v] = string(1, 'a' + rng() % 26); op.set(v, str[v]);
            int a = rng() % n, b = rng() % n;
            ll x = (int)(rng() % 9) - 4;
            auto p = pathFrom(a, b);
            for (int i = 0; i + 1 < (int)p.size(); i++) edge[par[p[i]] == p[i + 1] ? p[i] : p[i + 1]] += x;
            es.addPath(a, b, x);
            a = rng() % n; b = rng() % n;
            p = pathFrom(a, b);
            ll m = LLONG_MIN, sum = 0; string t;
            for (int y : p) m = max(m, val[y]), t += str[y];
            for (int i = 0; i + 1 < (int)p.size(); i++) sum += edge[par[p[i]] == p[i + 1] ? p[i] : p[i + 1]];
            CHECK(tm.path(a, b) == m);
            CHECK(op.fold(a, b) == t);
            CHECK(es.sumPath(a, b) == sum);
            ll sub = LLONG_MIN;
            for (int u = 0; u < n; u++) { int y = u; while (y != -1 && y != a) y = par[y]; if (y == a) sub = max(sub, val[u]); }
            CHECK(tm.subtree(a) == sub);
        }
    }
    for (int kind = 0; kind < 5; kind++) {
        int n = 200000;
        auto adj = randomTree(n, kind);
        vector<ll> val(n, 1);
        TreeMax tm(adj, val);
        EdgeSums es(adj);
        auto comp = [](pair<ll, ll> f, pair<ll, ll> g) {
            const ll M = 998244353;
            return pair<ll, ll>(f.first * g.first % M, (g.first * f.second + g.second) % M);
        };
        OrderedPath<pair<ll, ll>, decltype(comp)> op(adj, vector<pair<ll, ll>>(n, {2, 3}), comp, {1, 0});
        auto t0 = chrono::steady_clock::now();
        ll s = 0;
        for (int q = 0; q < 200000; q++) {
            int a = rng() % n, b = rng() % n;
            tm.set(a, q); s += tm.path(a, b);
            es.addPath(a, b, q); s += es.sumPath(b, a) & 1;
            op.set(a, {q, 1}); s += op.fold(a, b).second;
        }
        double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << "kind " << kind << " " << t << "s " << (s & 1) << "\n";
        CHECK(t < 5);
    }
}
