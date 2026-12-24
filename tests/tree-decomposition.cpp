#include "tree-decomposition/elimination.hpp"
#include "tree-decomposition/nice.hpp"
#include "tree-decomposition/independent_set.hpp"
#include "tree-decomposition/edge_tables.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef vector<set<int>> G;
void add(G& g, int a, int b) { if (a != b) g[a].insert(b), g[b].insert(a); }
void valid(const G& g, const TreeDecomposition& td) {
    int n = g.size(); CHECK((int)td.bag.size() == n); vector<int> tops(n, 0), seen(n, 0);
    auto has = [&](int i, int v) { return i != -1 && binary_search(td.bag[i].begin(), td.bag[i].end(), v); };
    for (int i = 0; i < n; i++) { CHECK(is_sorted(td.bag[i].begin(), td.bag[i].end())); CHECK(td.parent[i] == -1 || td.parent[i] > i); for (int v : td.bag[i]) { seen[v] = 1; if (!has(td.parent[i], v)) tops[v]++; } }
    for (int v = 0; v < n; v++) CHECK(seen[v] && tops[v] == 1);   // connected: exactly one top bag
    if (n <= 60) for (int u = 0; u < n; u++) for (int v : g[u]) { bool ok = false; for (int i = 0; i < n; i++) ok |= has(i, u) && has(i, v); CHECK(ok); }
}
int exactWidth(const G& g) { // DP over sets of eliminated vertices
    int n = g.size(); vector<int> f(1 << n, 99); f[0] = -1;
    for (int m = 0; m < 1 << n; m++) for (int v = 0; v < n; v++) if (!(m >> v & 1)) {
        int vis = 1 << v, deg = 0; vector<int> q{v};
        while (!q.empty()) { int u = q.back(); q.pop_back(); for (int x : g[u]) if (!(vis >> x & 1)) { vis |= 1 << x; if (m >> x & 1) q.push_back(x); else deg++; } }
        f[m | 1 << v] = min(f[m | 1 << v], max(f[m], deg)); }
    return n ? f[(1 << n) - 1] : 0;
}
int main() {
    mt19937 rng(13); int w2 = 0;
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 10; G g(n); int m = n ? rng() % (2 * n + 1) : 0; while (m--) add(g, rng() % n, rng() % n);
        auto td = eliminate(g); valid(g, td); int ex = exactWidth(g); CHECK(td.width() >= ex); if (ex <= 2) { CHECK(td.width() == max(ex, 0)); w2++; } else { CHECK(td.width() > 2); }
        // nice program: check bags by simulation
        vector<set<int>> st; vector<int> forgot(n, 0);
        for (auto [k, v] : makeNice(td)) { if (k == NiceStep::LEAF) st.push_back({}); else if (k == NiceStep::INTRODUCE) CHECK(st.back().insert(v).second); else if (k == NiceStep::FORGET) { CHECK(st.back().erase(v)); forgot[v]++; } else { auto a = st.back(); st.pop_back(); CHECK(a == st.back()); } CHECK((int)st.back().size() <= td.width() + 1); }
        CHECK(st.size() == 1 && st[0].empty()); for (int f : forgot) CHECK(f == 1);
        vector<long long> w(n); for (auto& x : w) x = (int)(rng() % 20) - 4;
        long long best = 0; for (int s = 0; s < 1 << n; s++) { long long t = 0; bool ok = true; for (int v = 0; v < n; v++) if (s >> v & 1) { t += w[v]; for (int u : g[v]) ok &= !(s >> u & 1); } if (ok) best = max(best, t); }
        CHECK(maxIndependentSet(g, w) == best);
        EdgeTables e(n); for (int v = 0; v < n; v++) e.single[v][1] = w[v];
        for (int v = 0; v < n; v++) for (int u : g[v]) if (u < v) e.addEdge(u, v, {{{0, 0}, {0, EdgeTables::NEG}}});
        auto [ok, val] = e.solve(); CHECK(ok == (ex <= 2)); if (ok) CHECK(val == best);
        // random tables on a multigraph
        EdgeTables z(n); struct Ed { int u, v; array<array<long long, 2>, 2> t; }; vector<Ed> es; G h(n);
        for (int k = n > 1 ? rng() % (2 * n) : 0; k--;) { int a = rng() % n, b = rng() % n; if (a == b) continue; Ed d{a, b, {}}; for (auto& r : d.t) for (auto& x : r) x = rng() % 8 ? (int)(rng() % 21) - 10 : EdgeTables::NEG; es.push_back(d); z.addEdge(a, b, d.t); add(h, a, b); }
        for (auto& s : z.single) s = {(int)(rng() % 10), (int)(rng() % 10)};
        auto single = z.single;
        long long bb = EdgeTables::NEG; for (int s = 0; s < 1 << n; s++) { long long t = 0; for (int v = 0; v < n; v++) t += single[v][s >> v & 1]; bool good = true; for (auto& d : es) { long long x = d.t[s >> d.u & 1][s >> d.v & 1]; if (x == EdgeTables::NEG) good = false; else t += x; } if (good) bb = max(bb, t); }
        auto r = z.solve(); CHECK(r.first == (exactWidth(h) <= 2)); if (r.first) { if (bb == EdgeTables::NEG) CHECK(r.second < -(1LL << 50)); else CHECK(r.second == bb); }
    }
    cerr << "width<=2: " << w2 << "\n";
    { int n = 100000; G g(n); add(g, 0, 1); vector<pair<int,int>> es{{0, 1}}; for (int v = 2; v < n; v++) { auto [a, b] = es[rng() % es.size()]; add(g, v, a); add(g, v, b); es.push_back({v, a}); es.push_back({v, b}); }
      vector<long long> w(n); for (auto& x : w) x = rng() % 1000000000; auto t = clock(); auto td = eliminate(g); CHECK(td.width() == 2); valid(g, td); auto a = maxIndependentSet(g, w); cerr << "td " << double(clock() - t) / CLOCKS_PER_SEC << "\n"; t = clock();
      EdgeTables e(n); for (int v = 0; v < n; v++) { e.single[v][1] = w[v]; for (int u : g[v]) if (u < v) e.addEdge(u, v, {{{0, 0}, {0, EdgeTables::NEG}}}); }
      CHECK(e.solve() == make_pair(true, a)); double s = double(clock() - t) / CLOCKS_PER_SEC; cerr << "tables " << s << "\n"; CHECK(s < 3); }
    { int R = 10, C = 200; G g(R * C); for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) { if (i) add(g, i * C + j, i * C + j - C); if (j) add(g, i * C + j, i * C + j - 1); } auto td = eliminate(g); vector<long long> one(R * C, 1); auto t = clock(); CHECK(maxIndependentSet(g, one) == R * C / 2); cerr << "grid width " << td.width() << " " << double(clock() - t) / CLOCKS_PER_SEC << "\n"; CHECK(double(clock() - t) / CLOCKS_PER_SEC < 5); }
}
