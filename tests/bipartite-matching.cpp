#include "bipartite-matching/kuhn.hpp"
#include "bipartite-matching/hopcroft_karp.hpp"
#include "bipartite-matching/konig.hpp"
#include "bipartite-matching/path_cover.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int L = rng() % 7, R = rng() % 7;
        vector<vector<int>> adj(L);
        HopcroftKarp g(L, R);
        int density = 1 + rng() % 4;
        for (int a = 0; a < L; a++) for (int b = 0; b < R; b++) if (rng() % 5 < (unsigned)density) {
            int copies = rng() % 8 == 0 ? 2 : 1;
            while (copies--) { adj[a].push_back(b); g.addEdge(a, b); }
        }
        vector<int> dp(1 << R, 0);            // dp[mask] = best size using right vertices in mask
        for (int a = 0; a < L; a++) for (int mask = (1 << R) - 1; mask >= 0; mask--)
            for (int b : adj[a]) if (mask >> b & 1) dp[mask] = max(dp[mask], 1 + dp[mask ^ 1 << b]);
        int best = dp[(1 << R) - 1];
        Kuhn k(adj, R);
        CHECK(k.solve() == best);
        CHECK(g.solve() == best);
        int c1 = 0, c2 = 0;
        for (int b = 0; b < R; b++) if (k.partner[b] != -1) { c1++; CHECK(count(adj[k.partner[b]].begin(), adj[k.partner[b]].end(), b)); }
        set<int> ds;
        for (int b = 0; b < R; b++) if (k.partner[b] != -1) CHECK(ds.insert(k.partner[b]).second);
        for (int a = 0; a < L; a++) if (g.matchL[a] != -1) { c2++; CHECK(g.matchR[g.matchL[a]] == a && count(adj[a].begin(), adj[a].end(), g.matchL[a])); }
        CHECK(c1 == best && c2 == best);
        Cover c = minVertexCover(g);
        int size = 0;
        for (char x : c.coverL) size += x;
        for (char x : c.coverR) size += x;
        CHECK(size == best);
        for (int a = 0; a < L; a++) for (int b : adj[a]) CHECK(c.coverL[a] || c.coverR[b]);
        // Hall deficiency: best = L - max(|S| - |N(S)|)
        int def = 0;
        for (int s = 0; s < 1 << L; s++) {
            int nb = 0;
            for (int a = 0; a < L; a++) if (s >> a & 1) for (int b : adj[a]) nb |= 1 << b;
            def = max(def, __builtin_popcount(s) - __builtin_popcount(nb));
        }
        CHECK(best == L - def);

        int n = rng() % 8;
        vector<int> name(n);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin(), name.end(), rng);
        vector<vector<int>> succ(n), after(n);
        vector<int> to(n, 0), reach(n, 0);
        for (int i = n - 1; i >= 0; i--) for (int j = i + 1; j < n; j++) if (rng() % 5 < (unsigned)density) {
            succ[name[i]].push_back(name[j]); to[name[i]] |= 1 << name[j];
            reach[name[i]] |= 1 << name[j] | reach[name[j]];
        }
        auto coverSize = [&](vector<int>& e) {     // fewest paths by DP over (used, current end)
            vector<vector<int>> f(1 << n, vector<int>(n + 1, 99));
            f[0][n] = 0;
            for (int mask = 0; mask < 1 << n; mask++) for (int v = 0; v <= n; v++) if (f[mask][v] < 99)
                for (int w = 0; w < n; w++) if (!(mask >> w & 1)) {
                    int cost = f[mask][v] + !(v < n && (e[v] >> w & 1));
                    f[mask | 1 << w][w] = min(f[mask | 1 << w][w], cost);
                }
            return *min_element(f.back().begin(), f.back().end());
        };
        auto paths = minPathCover(succ);
        CHECK((int)paths.size() == coverSize(to));
        vector<int> times(n, 0);
        for (auto& p : paths) for (size_t i = 0; i < p.size(); i++) { times[p[i]]++; if (i) CHECK(to[p[i - 1]] >> p[i] & 1); }
        CHECK(all_of(times.begin(), times.end(), [](int x) { return x == 1; }));
        for (int v = 0; v < n; v++) for (int w = 0; w < n; w++) if (reach[v] >> w & 1) after[v].push_back(w);
        int widest = 0;
        for (int mask = 0; mask < 1 << n; mask++) {
            bool ok = true;
            for (int v = 0; v < n; v++) if ((mask >> v & 1) && (reach[v] & mask)) ok = false;
            if (ok) widest = max(widest, __builtin_popcount(mask));
        }
        auto anti = maxAntichain(after);
        CHECK((int)anti.size() == widest && widest == (int)minPathCover(after).size());
        for (int v : anti) for (int w : anti) CHECK(!(reach[v] >> w & 1));
    }
    {   // Kuhn with 5000 + 5000, Hopcroft-Karp with 200000 + 200000 vertices
        int n = 5000; vector<vector<int>> adj(n);
        for (int i = 0; i < 6 * n; i++) adj[rng() % n].push_back(rng() % n);
        Kuhn k(adj, n); HopcroftKarp g(n, n); g.adj = adj;
        CHECK(k.solve() == g.solve());
        int m = 200000; HopcroftKarp h(m, m);
        for (int i = 0; i < 4 * m; i++) h.addEdge(rng() % m, rng() % m);
        CHECK(h.solve() > 0);
        // a chain that forces long augmenting paths
        int len = 50000; HopcroftKarp z(len, len);
        for (int i = 0; i < len; i++) { if (i + 1 < len) z.addEdge(i, i + 1); z.addEdge(i, i); }
        CHECK(z.solve() == len);
    }
}
