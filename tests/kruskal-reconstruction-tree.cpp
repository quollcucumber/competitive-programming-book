#include "kruskal-reconstruction-tree/krt.hpp"
#include "kruskal-reconstruction-tree/reach_sum.hpp"
#include "kruskal-reconstruction-tree/bottleneck_dsu.hpp"
#include "kruskal-reconstruction-tree/vertex_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
mt19937 rng(5);

int main() {
    for (int it = 0; it < 8000; it++) {
        int n = 1 + rng() % 9, m = rng() % 14, W = 1 + rng() % 12;
        vector<WeightedEdge> e(m);
        vector<vector<int>> adj(n);
        for (auto& x : e) {
            x = {(ll)(rng() % W), (int)(rng() % n), (int)(rng() % n)};
            if (x.u != x.v) adj[x.u].push_back(x.v), adj[x.v].push_back(x.u);
        }
        const ll INF = LLONG_MAX;
        vector<vector<ll>> b(n, vector<ll>(n, INF));
        for (int i = 0; i < n; i++) b[i][i] = -1;
        for (auto& x : e) if (x.u != x.v) b[x.u][x.v] = b[x.v][x.u] = min(b[x.u][x.v], x.w);
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            b[i][j] = min(b[i][j], max(b[i][k], b[k][j]));
        ReconstructionTree t(n, e);
        ReachSums rs(n, e);
        BottleneckDsu d(n);
        auto s = e;
        sort(s.begin(), s.end(), [](auto& x, auto& y) { return x.w < y.w; });
        for (auto& x : s) d.addEdge(x.u, x.v, x.w);
        vector<ll> val(n, 0);
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (u != v) {
            CHECK(t.bottleneck(u, v) == b[u][v]);
            CHECK(d.bottleneck(u, v) == b[u][v]);
        }
        for (int q = 0; q < 15; q++) {
            int v = rng() % n; ll x = rng() % 10;
            val[v] += x; rs.add(v, x);
            v = rng() % n; ll w = (int)(rng() % (W + 2)) - 1, sum = 0;
            int c = t.component(v, w);
            for (int u = 0; u < n; u++) {
                bool r = b[v][u] <= w || u == v;
                if (r) sum += val[u];
                CHECK(r == (t.first[c] <= t.pos[u] && t.pos[u] < t.last[c]));
            }
            CHECK(rs.reach(v, w) == sum);
        }
        vector<int> order(n), when(n);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        for (int i = 0; i < n; i++) when[order[i]] = i;
        auto par = vertexReconstruction(adj, order);
        for (int v = 0; v < n; v++) {
            vector<char> seen(n, 0);
            vector<int> st = {v};
            seen[v] = 1;
            while (!st.empty()) { int x = st.back(); st.pop_back(); for (int y : adj[x]) if (when[y] <= when[v] && !seen[y]) seen[y] = 1, st.push_back(y); }
            for (int u = 0; u < n; u++) { int x = u; while (x != -1 && x != v) x = par[x]; CHECK((x == v) == (bool)seen[u]); }
        }
    }
    for (int kind = 0; kind < 3; kind++) {
        int n = 200000, m = kind == 2 ? 400000 : n - 1;
        vector<WeightedEdge> e;
        vector<vector<int>> adj(n);
        for (int i = 0; i < m; i++) {
            WeightedEdge x = kind == 0 ? WeightedEdge{i, i, i + 1} : kind == 1 ? WeightedEdge{(ll)rng(), i, i + 1}
                : WeightedEdge{(ll)rng(), (int)(rng() % n), (int)(rng() % n)};
            e.push_back(x);
            if (x.u != x.v) adj[x.u].push_back(x.v), adj[x.v].push_back(x.u);
        }
        auto t0 = chrono::steady_clock::now();
        ReachSums rs(n, e);
        BottleneckDsu d(n);
        sort(e.begin(), e.end(), [](auto& x, auto& y) { return x.w < y.w; });
        for (auto& x : e) d.addEdge(x.u, x.v, x.w);
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        ll s = vertexReconstruction(adj, order)[0];
        for (int q = 0; q < 200000; q++) {
            int u = rng() % n, v = (u + 1 + rng() % (n - 1)) % n;
            ll x = rs.tree.bottleneck(u, v);
            CHECK(x == d.bottleneck(u, v));
            rs.add(u, q); s += rs.reach(v, e[rng() % m].w);
        }
        double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << kind << " " << t << " " << (s & 1) << "\n";
        CHECK(t < 5);
    }
}
