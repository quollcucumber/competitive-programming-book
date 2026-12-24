#include "bellman-ford-floyd/bellman_ford.hpp"
#include "bellman-ford-floyd/negative_cycle.hpp"
#include "bellman-ford-floyd/potentials.hpp"
#include "bellman-ford-floyd/spfa.hpp"
#include "bellman-ford-floyd/floyd_warshall.hpp"
#include "bellman-ford-floyd/closure.hpp"
#include "bellman-ford-floyd/johnson.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;
using Mat = vector<vector<ll>>;
mt19937 rng(11);

// all[k][s][v] = cheapest walk with exactly k edges
Mat brute(int n, const vector<Edge>& es, bool& anyNeg) {
    vector<Mat> all(n + 1, Mat(n, vector<ll>(n, INF)));
    for (int s = 0; s < n; s++) all[0][s][s] = 0;
    for (int k = 0; k < n; k++) for (int s = 0; s < n; s++) for (auto [u, v, w] : es)
        if (all[k][s][u] != INF) all[k + 1][s][v] = min(all[k + 1][s][v], all[k][s][u] + w);
    Mat best(n, vector<ll>(n, INF));
    for (int k = 0; k <= n; k++) for (int s = 0; s < n; s++) for (int v = 0; v < n; v++)
        best[s][v] = min(best[s][v], all[k][s][v]);
    Mat res = best;
    anyNeg = false;
    for (int x = 0; x < n; x++) if (best[x][x] < 0) {
        anyNeg = true;
        for (int s = 0; s < n; s++) for (int v = 0; v < n; v++)
            if (best[s][x] != INF && best[x][v] != INF) res[s][v] = MINUS_INF;
    }
    return res;
}

double secs(function<void()> f) {
    auto t = chrono::steady_clock::now();
    f();
    return chrono::duration<double>(chrono::steady_clock::now() - t).count();
}

int main() {
    int negs = 0, total = 0;
    for (int it = 0; it < 40000; it++) {
        int n = 1 + rng() % 7, m = rng() % 15, lo = rng() % 6, hi = 1 + rng() % 8;
        vector<Edge> es;
        vector<vector<pair<int, ll>>> adj(n);
        Mat mat(n, vector<ll>(n, FAR));
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            ll w = (ll)(rng() % (lo + hi)) - lo;
            es.push_back({u, v, w});
            adj[u].push_back({v, w});
            mat[u][v] = min(mat[u][v], w);
        }
        bool neg;
        Mat D = brute(n, es, neg);
        total++; negs += neg;
        for (int s = 0; s < n; s++) {
            CHECK(bellmanFord(n, es, s) == D[s]);
            auto q = spfa(adj, s);
            bool reachNeg = count(D[s].begin(), D[s].end(), MINUS_INF) > 0;
            CHECK(q.has_value() == !reachNeg);
            if (q) CHECK(*q == D[s]);
        }
        auto cyc = negativeCycle(n, es);
        CHECK(cyc.empty() == !neg);
        if (neg) {
            ll sum = 0;
            for (size_t i = 0; i < cyc.size(); i++) {
                ll w = mat[cyc[i]][cyc[(i + 1) % cyc.size()]];
                CHECK(w != FAR);
                sum += w;
            }
            CHECK(sum < 0 && set<int>(cyc.begin(), cyc.end()).size() == cyc.size());
        }
        auto x = potentials(n, es);
        CHECK(x.has_value() == !neg);
        if (x) for (auto [u, v, w] : es) CHECK((*x)[v] - (*x)[u] <= w && (*x)[v] <= 0);
        AllPairs fw(mat);
        auto jo = johnson(n, es);
        CHECK(jo.has_value() == !neg);
        if (jo) CHECK(*jo == D);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            ll want = D[i][j] == INF ? FAR : D[i][j] == MINUS_INF ? -FAR : D[i][j];
            CHECK(fw.d[i][j] == want);
            if (!neg && i != j && want != FAR) {
                vector<int> p{i};
                fw.appendPath(i, j, p);
                ll sum = 0;
                for (size_t t = 1; t < p.size(); t++) { CHECK(mat[p[t - 1]][p[t]] != FAR); sum += mat[p[t - 1]][p[t]]; }
                CHECK(p.back() == j && sum == want && set<int>(p.begin(), p.end()).size() == p.size());
            }
        }
        vector<bitset<8>> r(n);
        for (auto [u, v, w] : es) r[u][v] = 1;
        auto r0 = r;
        transitiveClosure(r);
        for (int i = 0; i < n; i++) {
            vector<bool> seen(n, false);
            function<void(int)> go = [&](int u) { for (int v = 0; v < n; v++) if (r0[u][v] && !seen[v]) seen[v] = true, go(v); };
            go(i);
            for (int j = 0; j < n; j++) CHECK(seen[j] == r[i][j]);
        }
    }
    CHECK(negs > total / 10 && negs < total * 9 / 10);

    // Examples from the text.
    vector<Edge> ex{{3, 4, 1}, {1, 3, 2}, {2, 1, -3}, {0, 2, 6}, {0, 1, 4}};
    CHECK((bellmanFord(5, ex, 0) == vector<ll>{0, 3, 6, 5, 6}));
    CHECK((*potentials(5, ex) == vector<ll>{0, -3, 0, -1, 0}));
    auto ex2 = ex;
    ex2.push_back({3, 2, 0});
    CHECK((bellmanFord(5, ex2, 0) == vector<ll>{0, MINUS_INF, MINUS_INF, MINUS_INF, MINUS_INF}));
    CHECK(!potentials(3, {{1, 0, -2}, {0, 2, 5}, {2, 1, -4}}));
    CHECK((*potentials(3, {{1, 0, -2}, {0, 2, 5}, {2, 1, -3}}) == vector<ll>{-5, -3, 0}));
    Mat f(4, vector<ll>(4, FAR));
    f[0][1] = 5; f[0][2] = 4; f[1][2] = -2; f[2][3] = 1; f[3][0] = 2; f[3][1] = 4;
    AllPairs fe(f);
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) cout << fe.d[i][j] << "(" << fe.mid[i][j] << ")" << (j == 3 ? "\n" : " ");

    // Large cases. Exponential blow-up must not overflow in Floyd-Warshall.
    int n = 60;
    AllPairs blow(Mat(n, vector<ll>(n, -1000000000)));
    for (auto& row : blow.d) for (ll v : row) CHECK(v == -FAR);
    n = 2500;
    vector<Edge> big;
    for (int i = n - 1; i >= 1; i--) big.push_back({i - 1, i, -1000000000});
    for (int i = 0; i < 5000; i++) { int a = rng() % n, b = rng() % n; big.push_back({min(a, b), max(a, b), (ll)(rng() % 1000000000)}); if (a == b) big.pop_back(); }
    CHECK(secs([&] { auto d = bellmanFord(n, big, 0); for (int i = 0; i < n; i++) CHECK(d[i] == -1000000000LL * i); }) < 1);
    big.push_back({n - 1, 0, 1000000000LL * (n - 1) - 1});  // one cycle of weight -1
    CHECK(secs([&] { CHECK((int)negativeCycle(n, big).size() == n); }) < 2);
    n = 500;
    Mat g(n, vector<ll>(n, FAR));
    vector<Edge> ge;
    vector<ll> pot(n);
    for (auto& p : pot) p = rng() % 1000000;
    for (int i = 0; i < 20000; i++) {
        int u = rng() % n, v = rng() % n;
        ll w = (ll)(rng() % 1000000) + pot[u] - pot[v];
        ge.push_back({u, v, w});
        g[u][v] = min(g[u][v], w);
    }
    cout << "Floyd 500: " << secs([&] {
        AllPairs a(g);
        auto j = johnson(n, ge);
        CHECK(j);
        for (int s = 0; s < n; s++) for (int v = 0; v < n; v++) CHECK((*j)[s][v] == (a.d[s][v] == FAR ? UNREACHED : a.d[s][v]));
    }) << " s with Johnson\n";
    n = 4000;
    vector<bitset<4000>> c(n);
    for (int i = 0; i < n; i++) c[i][(i + 1) % n] = 1;
    for (int i = 0; i < 20000; i++) c[rng() % n][rng() % n] = 1;
    double t = secs([&] { transitiveClosure(c); });
    cout << "closure 4000: " << t << " s\n";
    for (auto& row : c) CHECK(row.all());
}
