#include "generating-functions/partitions.hpp"
#include "generating-functions/labelled.hpp"
#include "generating-functions/unlabelled_trees.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
int main() {
    mt19937 rng(1);
    int N = 2000;
    vector<ll> dp(N + 1);
    dp[0] = 1;
    for (int s = 1; s <= N; s++) for (int t = s; t <= N; t++) dp[t] = (dp[t] + dp[t - s]) % MOD;
    CHECK(dp == partitionsPentagonal(N));
    for (int n = 0; n < 60; n++) CHECK(partitionsPentagonal(n) == vector<ll>(dp.begin(), dp.begin() + n + 1));
    CHECK(multisets(vector<ll>(N + 1, 1)) == dp);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 30;
        vector<ll> cnt(n), want(n);
        for (ll& x : cnt) x = rng() % 4;
        want[0] = 1;
        for (int s = 1; s < n; s++) for (int c = 0; c < cnt[s]; c++)
            for (int t = s; t < n; t++) want[t] = (want[t] + want[t - s]) % MOD;
        CHECK(want == multisets(cnt));
    }
    // connected graphs by enumerating every graph
    auto conn = connectedGraphs(6);
    CHECK(conn[0] == 0 && connectedGraphs(0)[0] == 0 && bellNumbers(0)[0] == 1);
    for (int n = 1; n <= 6; n++) {
        vector<pair<int, int>> e;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) e.push_back({i, j});
        ll count = 0;
        for (int mask = 0; mask < 1 << e.size(); mask++) {
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            function<int(int)> find = [&](int v) { return p[v] == v ? v : p[v] = find(p[v]); };
            int comps = n;
            for (size_t i = 0; i < e.size(); i++) if (mask >> i & 1) {
                int a = find(e[i].first), b = find(e[i].second);
                if (a != b) p[a] = b, comps--;
            }
            count += comps == 1;
        }
        CHECK(count == conn[n]);
    }
    // larger ones by the component-of-vertex-1 recurrence, and Bell by its recurrence
    int M = 300;
    vector<vector<ll>> C(M + 1, vector<ll>(M + 1));
    for (int i = 0; i <= M; i++) for (int j = C[i][0] = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
    vector<ll> c(M + 1), b(M + 1);
    b[0] = 1;
    for (ll n = 1; n <= M; n++) {
        c[n] = power(2, n * (n - 1) / 2);
        for (ll k = 1; k < n; k++)
            c[n] = (c[n] + MOD - C[n - 1][k - 1] * c[k] % MOD * power(2, (n - k) * (n - k - 1) / 2) % MOD) % MOD;
        for (int k = 0; k < n; k++) b[n] = (b[n] + C[n - 1][k] * b[k]) % MOD;
    }
    CHECK(c == connectedGraphs(M));
    CHECK(b == bellNumbers(M));
    // unlabelled rooted trees: distinct canonical strings of all parent arrays
    auto t = rootedTrees(9);
    for (int n = 1; n <= 9; n++) {
        set<string> forms;
        vector<int> par(n, -1);
        function<string(int)> form = [&](int v) {
            vector<string> ch;
            for (int u = v + 1; u < n; u++) if (par[u] == v) ch.push_back(form(u));
            sort(ch.begin(), ch.end());
            string s = "(";
            for (auto& x : ch) s += x;
            return s + ")";
        };
        function<void(int)> go = [&](int v) {
            if (v == n) { forms.insert(form(0)); return; }
            for (int p = 0; p < v; p++) par[v] = p, go(v + 1);
        };
        go(1);
        CHECK((ll)forms.size() == t[n]);
        CHECK(rootedTrees(n)[n] == t[n]);
    }
    double t0 = now();
    auto big = partitionsPentagonal(200000);
    cerr << "pent " << now() - t0 << "\n"; CHECK(now() - t0 < 3);
    t0 = now();
    CHECK(multisets(vector<ll>(200001, 1)) == big);
    cerr << "multisets " << now() - t0 << "\n"; CHECK(now() - t0 < 5);
    t0 = now(); connectedGraphs(200000); bellNumbers(200000);
    cerr << "labelled " << now() - t0 << "\n"; CHECK(now() - t0 < 6);
    t0 = now(); rootedTrees(5000); cerr << "trees " << now() - t0 << "\n"; CHECK(now() - t0 < 2);
}
