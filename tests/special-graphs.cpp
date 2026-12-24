#include "special-graphs/bron_kerbosch.hpp"
#include "special-graphs/chordal.hpp"
#include "special-graphs/chromatic_number.hpp"
#include "special-graphs/edge_colouring.hpp"
#include "special-graphs/max_clique.hpp"
#include "special-graphs/small_cycles.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int main() {
    mt19937 rng(7);
    for (int it = 0; it < 30000; it++) {
        int n = rng() % 9, p = rng() % 100;
        vector<vector<int>> adj(n); vector<int> mask(n, 0); vector<uint64_t> big(n, 0); MaxClique<64> mc(n);
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (int(rng() % 100) < p) {
            adj[i].push_back(j); adj[j].push_back(i); mask[i] |= 1 << j; mask[j] |= 1 << i; big[i] |= 1ull << j; big[j] |= 1ull << i; mc.addEdge(i, j); }
        int F = 1 << n; vector<char> clique(F), indep(F); int bc = 0, bi = 0; set<uint64_t> maximal;
        bool chordal = true;
        for (int S = 0; S < F; S++) {
            clique[S] = indep[S] = 1; int deg2 = 1;
            for (int v = 0; v < n; v++) if (S >> v & 1) { if ((mask[v] & S) != (S ^ 1 << v)) clique[S] = 0; if (mask[v] & S) indep[S] = 0; if (__builtin_popcount(mask[v] & S) != 2) deg2 = 0; }
            if (clique[S]) bc = max(bc, __builtin_popcount(S));
            if (indep[S]) bi = max(bi, __builtin_popcount(S));
            if (deg2 && __builtin_popcount(S) >= 4) {  // 2-regular induced: connected means a long cycle
                int c = S & -S; for (int k = 0; k < n; k++) for (int v = 0; v < n; v++) if (c >> v & 1) c |= mask[v] & S;
                if (c == S) chordal = false;
            }
        }
        for (int S = 0; S < F; S++) if (clique[S]) { bool mx = true; for (int v = 0; v < n; v++) if (!(S >> v & 1) && clique[S | 1 << v]) mx = false; if (mx) maximal.insert(S); }
        set<uint64_t> got; auto rep = [&](uint64_t R) { CHECK(got.insert(R).second); };
        maximalCliques(big, 0, F - 1, 0, rep);
        CHECK(got == maximal);
        auto c = mc.solve(); int S = 0; for (int v : c) S |= 1 << v;
        CHECK((int)c.size() == bc && clique[S]);
        vector<int> dp(F, 99); dp[0] = 0;
        for (int S = 1; S < F; S++) for (int T = S; T; T = (T - 1) & S) if (indep[T]) dp[S] = min(dp[S], dp[S ^ T] + 1);
        CHECK(chromaticNumber(mask) == dp[F - 1]);
        auto order = perfectEliminationOrder(adj);
        CHECK(n == 0 || order.empty() == !chordal);
        if (chordal) {
            CHECK((int)order.size() == n); int later = 0;
            for (int i = n - 1; i >= 0; i--) { CHECK(clique[(mask[order[i]] & later) | 1 << order[i]]); later |= 1 << order[i]; }
            auto r = solveChordal(adj, order);
            CHECK(r.cliqueSize == bc && dp[F - 1] == bc && (int)r.independentSet.size() == bi);
            int I = 0; for (int v : r.independentSet) I |= 1 << v; CHECK(indep[I]);
            for (int v = 0; v < n; v++) for (int u : adj[v]) CHECK(r.colour[u] != r.colour[v] && r.colour[v] < bc);
        }
        auto E = [&](int a, int b) { return mask[a] >> b & 1; };
        long long tri = 0, four = 0, t2 = 0;
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int c = 0; c < n; c++) if (E(a, b) && E(b, c)) { tri += E(a, c); if (a != c) for (int d = 0; d < n; d++) if (d != b && E(c, d) && E(d, a)) four++; }
        DegreeOrder o(adj); o.triangles([&](int a, int b, int c) { CHECK(E(a, b) && E(b, c) && E(a, c)); t2++; });
        CHECK(t2 * 6 == tri && o.fourCycles() * 8 == four);
        int L = rng() % 5, R = rng() % 5, m = L && R ? rng() % 13 : 0; vector<pair<int,int>> es; vector<int> d(L + R, 0);
        for (int i = 0; i < m; i++) { es.push_back({rng() % L, rng() % R}); d[es[i].first]++; d[L + es[i].second]++; }
        auto col = colourEdges(L, R, es); int D = L + R ? *max_element(d.begin(), d.end()) : 0;
        for (int i = 0; i < m; i++) { CHECK(col[i] >= 0 && col[i] < D); for (int j = 0; j < i; j++) if (es[i].first == es[j].first || es[i].second == es[j].second) CHECK(col[i] != col[j]); }
    }
    { int n = 200000; vector<vector<int>> adj(n);  // a random 3-tree is chordal
      vector<array<int,3>> tri = {{0, 1, 2}}; auto e = [&](int a, int b) { adj[a].push_back(b); adj[b].push_back(a); }; e(0, 1); e(1, 2); e(0, 2);
      for (int v = 3; v < n; v++) { auto t = tri[rng() % tri.size()]; for (int u : t) e(u, v); tri.push_back({t[0], t[1], v}); tri.push_back({t[0], v, t[2]}); }
      TIMED("chordal 2e5", 2, { auto o = perfectEliminationOrder(adj); CHECK((int)o.size() == n); CHECK(solveChordal(adj, o).cliqueSize == 4); });
      long long c = 0; DegreeOrder o(adj); TIMED("triangles 6e5 edges", 2, o.triangles([&](int, int, int) { c++; })); CHECK(c == 1 + 3LL * (n - 3)); }
    { int n = 2000; vector<vector<int>> adj(n); int m = 0; for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (rng() % 8 == 0) adj[i].push_back(j), adj[j].push_back(i), m++;
      DegreeOrder o(adj); TIMED("four-cycles 2.5e5 edges", 3, o.fourCycles()); }
    { int n = 200; MaxClique<200> mc(n); for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (rng() % 2) mc.addEdge(i, j); TIMED("max clique 200", 5, mc.solve()); }
    { vector<int> a(20, 0); for (int i = 0; i < 20; i++) for (int j = 0; j < i; j++) if (rng() % 2) a[i] |= 1 << j, a[j] |= 1 << i; TIMED("chromatic 20", 3, chromaticNumber(a)); }
    { vector<uint64_t> a(48, 0); for (int i = 0; i < 48; i++) for (int j = 0; j < i; j++) if (i / 3 != j / 3) a[i] |= 1ull << j, a[j] |= 1ull << i;
      long long c = 0; auto rep = [&](uint64_t) { c++; }; TIMED("3^16 maximal cliques", 8, maximalCliques(a, 0, (1ull << 48) - 1, 0, rep)); CHECK(c == 43046721); }
    { vector<pair<int,int>> es; for (int i = 0; i < 100000; i++) es.push_back({rng() % 1000, rng() % 1000}); TIMED("edge colouring 1e5", 3, colourEdges(1000, 1000, es)); }
}
