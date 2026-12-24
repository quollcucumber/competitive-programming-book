#include "centroid-decomposition/centroid.hpp"
#include "centroid-decomposition/count_pairs.hpp"
#include "centroid-decomposition/centroid_tree.hpp"
#include "centroid-decomposition/distance_sum.hpp"
#include "centroid-decomposition/radius_sum.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
mt19937 rng(11);

WeightedTree randomTree(int n, int kind, int maxLen) {
    WeightedTree adj(n);
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), rng);
    for (int i = 1; i < n; i++) {
        int p = kind == 0 ? i - 1 : kind == 1 ? 0 : kind == 2 ? max<int>(0, i - 1 - rng() % 3)
              : kind == 3 ? (i - 1) / 2 : rng() % i;
        ll len = maxLen == 1 ? 1 : rng() % (maxLen + 1);
        adj[name[i]].push_back({name[p], len});
        adj[name[p]].push_back({name[i], len});
    }
    return adj;
}
vector<vector<ll>> distances(const WeightedTree& adj) {
    int n = adj.size();
    vector<vector<ll>> d(n, vector<ll>(n, 0));
    for (int s = 0; s < n; s++) {
        function<void(int, int)> go = [&](int v, int p) {
            for (auto [to, len] : adj[v]) if (to != p) d[s][to] = d[s][v] + len, go(to, v);
        };
        go(s, -1);
    }
    return d;
}

int main() {
    CHECK(countClosePairs({}, 5) == 0);
    for (int it = 0; it < 8000; it++) {
        int n = 1 + rng() % 12;
        auto adj = randomTree(n, rng() % 5, 1 + rng() % 5);
        auto d = distances(adj);
        ll lim = rng() % 15, want = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) want += d[i][j] <= lim;
        CHECK(countClosePairs(adj, lim) == want);
        vector<int> times(n, 0);
        centroidDecompose(adj, [&](int c, auto& parts) {
            int total = 1;
            for (auto& p : parts) total += p.size();
            for (auto& p : parts) {
                CHECK(2 * (int)p.size() <= total);
                for (auto [v, dv] : p) CHECK(dv == d[c][v]);
            }
            times[c]++;
        });
        for (int t : times) CHECK(t == 1);
        CentroidTree ct(adj);
        for (int v = 0; v < n; v++) {
            CHECK((1 << (ct.up[v].size() - 1)) <= n && ct.up[v].back().c == v);
            for (int i = 0; i < (int)ct.up[v].size(); i++) {
                auto s = ct.up[v][i];
                CHECK(s.dist == d[v][s.c]);
                CHECK(s.child == (i + 1 < (int)ct.up[v].size() ? ct.up[v][i + 1].c : -1));
            }
        }
        DistanceSums ds(adj);
        auto unit = randomTree(n, rng() % 5, 1);
        auto du = distances(unit);
        RadiusSums rs(unit);
        vector<ll> w(n, 0);
        for (int q = 0; q < 12; q++) {
            int v = rng() % n; ll x = (int)(rng() % 11) - 5;
            w[v] += x; ds.add(v, x); rs.add(v, x);
            v = rng() % n; ll r = rng() % (n + 2), a = 0, b = 0;
            for (int u = 0; u < n; u++) a += w[u] * d[u][v], b += du[u][v] <= r ? w[u] : 0;
            CHECK(ds.sum(v) == a);
            CHECK(rs.within(v, r) == b);
        }
    }
    for (int kind = 0; kind < 5; kind++) {
        int n = 200000;
        auto adj = randomTree(n, kind, 1000), unit = randomTree(n, kind, 1);
        auto t0 = chrono::steady_clock::now();
        ll s = countClosePairs(adj, 5000);
        double t1 = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        DistanceSums ds(adj);
        RadiusSums rs(unit);
        for (int q = 0; q < 200000; q++) {
            ds.add(rng() % n, 5); s += ds.sum(rng() % n);
            rs.add(rng() % n, 5); s += rs.within(rng() % n, rng() % 100);
        }
        double t = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << kind << " " << t1 << " " << t << " " << (s & 1) << "\n";
        CHECK(t < 6);
    }
}
