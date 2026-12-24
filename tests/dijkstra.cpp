#include "dijkstra/heap.hpp"
#include "dijkstra/dense.hpp"
#include "dijkstra/parity.hpp"
#include "dijkstra/count.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using Adj = vector<vector<pair<int, long long>>>;
const long long INF = LLONG_MAX;

int main() {
    mt19937 rng(3);
    for (int it = 0; it < 30000; it++) {
        int n = 1 + rng() % 7, m = rng() % 14, lo = rng() % 2, hi = 1 + rng() % 6;
        Adj adj(n);
        vector<vector<long long>> mat(n, vector<long long>(n, INF));
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            long long w = lo + rng() % hi;
            adj[u].push_back({v, w});
            mat[u][v] = min(mat[u][v], w);
        }
        for (int s = 0; s < n; s++) {
            // best[k][v] = cheapest walk with exactly k edges
            int K = 2 * n + 2;
            vector<vector<long long>> best(K + 1, vector<long long>(n, INF));
            best[0][s] = 0;
            for (int k = 0; k < K; k++) for (int u = 0; u < n; u++) if (best[k][u] < INF)
                for (auto [v, w] : adj[u]) best[k + 1][v] = min(best[k + 1][v], best[k][u] + w);
            vector<long long> d(n, INF);
            vector<array<long long, 2>> par(n, {INF, INF});
            for (int k = 0; k <= K; k++) for (int v = 0; v < n; v++) {
                d[v] = min(d[v], best[k][v]);
                par[v][k % 2] = min(par[v][k % 2], best[k][v]);
            }
            auto r = dijkstra(adj, s);
            CHECK(r.dist == d);
            CHECK(denseDijkstra(mat, s) == d);
            CHECK(parityDistances(adj, s) == par);
            for (int v = 0; v < n; v++) {
                if (v == s || d[v] == INF) { CHECK(r.parent[v] == -1); continue; }
                int x = v, steps = 0;
                for (; x != s; x = r.parent[x]) {
                    CHECK(++steps <= n && d[r.parent[x]] + mat[r.parent[x]][x] == d[x]);
                }
            }
            if (lo == 1) {  // count by enumerating all walks no longer than the largest distance
                vector<long long> cnt(n, 0);
                function<void(int, long long)> go = [&](int u, long long t) {
                    if (t != d[u]) return;  // prefixes of shortest paths are shortest
                    cnt[u]++;
                    for (auto [v, w] : adj[u]) go(v, t + w);
                };
                go(s, 0);
                auto [cd, ways] = countShortestPaths(adj, s, 1000000007);
                CHECK(cd == d && ways == cnt);
                auto w2 = countShortestPaths(adj, s, 2).second;
                for (int v = 0; v < n; v++) CHECK(w2[v] == cnt[v] % 2);
            }
        }
    }
    auto und = [](int n, vector<array<int, 3>> e, bool both) {
        Adj a(n);
        for (auto [u, v, w] : e) { a[u].push_back({v, w}); if (both) a[v].push_back({u, w}); }
        return a;
    };
    auto a = und(5, {{0, 1, 7}, {0, 2, 2}, {1, 2, 3}, {1, 3, 1}, {2, 3, 8}, {2, 4, 9}, {3, 4, 2}}, true);
    auto r = dijkstra(a, 0);
    CHECK((r.dist == vector<long long>{0, 5, 2, 6, 8} && r.parent == vector<int>{-1, 2, 0, 1, 3}));
    auto p = parityDistances(und(4, {{0, 1, 2}, {1, 2, 2}, {0, 2, 5}, {2, 3, 1}}, true), 0);
    CHECK((p == vector<array<long long, 2>>{{0, 9}, {7, 2}, {4, 5}, {6, 5}}));
    auto c = countShortestPaths(und(4, {{0, 1, 1}, {0, 2, 2}, {1, 2, 1}, {1, 3, 3}, {2, 3, 2}}, false), 0, 1000);
    CHECK((c.first == vector<long long>{0, 1, 2, 4} && c.second == vector<long long>{1, 1, 2, 3}));

    int n = 200000, m = 1000000;
    Adj big(n);
    for (int i = 1; i < n; i++) big[i - 1].push_back({i, 1000000000});
    for (int i = 0; i < m; i++) big[rng() % n].push_back({(int)(rng() % n), 1 + rng() % 1000000000});
    auto t0 = chrono::steady_clock::now();
    auto b = dijkstra(big, 0);
    double sec = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cout << "n=200000 m=1.2e6: " << sec << " s\n";
    CHECK(sec < 3);
    for (int u = 0; u < n; u++) for (auto [v, w] : big[u]) CHECK(b.dist[v] <= b.dist[u] + w);
    CHECK(countShortestPaths(big, 0, 1000000007).first == b.dist);
    int N = 4000;
    vector<vector<long long>> mat(N, vector<long long>(N));
    Adj da(N);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) mat[i][j] = rng() % 1000000000;
    t0 = chrono::steady_clock::now();
    auto dd = denseDijkstra(mat, 0);
    CHECK(chrono::duration<double>(chrono::steady_clock::now() - t0).count() < 2);
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) da[i].push_back({j, mat[i][j]});
    CHECK(dijkstra(da, 0).dist == dd);
}
