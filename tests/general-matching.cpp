#include "general-matching/blossom.hpp"
#include "general-matching/tutte.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int run(int n, const vector<pair<int,int>>& es) {
    GeneralMatching g(n);
    set<pair<int,int>> has;
    for (auto [u, v] : es) g.addEdge(u, v), has.insert({u, v}), has.insert({v, u});
    int size = g.solve(), covered = 0;
    for (int v = 0; v < n; v++) if (g.mate[v] != -1) {
        covered++;
        CHECK(g.mate[v] != v && g.mate[g.mate[v]] == v && has.count({v, g.mate[v]}));
    }
    CHECK(covered == 2 * size);
    return size;
}
int brute(int n, const vector<pair<int,int>>& es) {
    vector<int> adj(n, 0), dp(1 << n, 0);
    for (auto [u, v] : es) if (u != v) adj[u] |= 1 << v, adj[v] |= 1 << u;
    for (int S = 1; S < 1 << n; S++) {
        int v = __builtin_ctz(S);
        dp[S] = dp[S ^ 1 << v];
        for (int u = 0; u < n; u++) if ((adj[v] & S) >> u & 1)
            dp[S] = max(dp[S], 1 + dp[S ^ 1 << v ^ 1 << u]);
    }
    return dp[(1 << n) - 1];
}
int main() {
    mt19937_64 rng(1);
    CHECK(run(0, {}) == 0 && run(1, {}) == 0);
    for (int it = 0; it < 60000; it++) {
        int n = rng() % 11 + 1, m = rng() % (2 * n + 1);
        vector<pair<int,int>> es;
        for (int i = 0; i < m; i++) es.push_back({rng() % n, rng() % n});  // loops, repeats
        int b = brute(n, es);
        CHECK(run(n, es) == b);
        if (it % 4 == 0) CHECK(matchingSizeByRank(n, es, rng) == b);
    }
    // Planted odd cycles hanging together: many nested blossoms.
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 60 + 10;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        vector<pair<int,int>> es;
        for (int i = 1; i < n; i++) es.push_back({p[i], p[i - 1 - rng() % min(i, 3)]});
        for (int i = 0; i < n / 3; i++) es.push_back({rng() % n, rng() % n});
        CHECK(run(n, es) == matchingSizeByRank(n, es, rng));
    }
    vector<pair<int,int>> dense, sparse, tri;
    for (int i = 0; i < 500; i++) for (int j = 0; j < i; j++) dense.push_back({i, j});
    int N = 5000;
    for (int i = 0; i < 20000; i++) sparse.push_back({rng() % N, rng() % N});
    for (int i = 0; i + 2 < 5001; i += 2) tri.insert(tri.end(), {{i, i + 1}, {i + 1, i + 2}, {i, i + 2}});
    GeneralMatching a(500), b(N), c(5001);
    for (auto [u, v] : dense) a.addEdge(u, v);
    for (auto [u, v] : sparse) b.addEdge(u, v);
    for (auto [u, v] : tri) c.addEdge(u, v);
    TIMED("dense 500", 2, CHECK(a.solve() == 250));
    TIMED("sparse 5000", 3, b.solve());
    TIMED("triangles 5001", 3, CHECK(c.solve() == 2500));
    TIMED("rank 500", 3, CHECK(matchingSizeByRank(500, dense, rng) == 250));
}
