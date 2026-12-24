#include "meet-in-the-middle/subset_sums.hpp"
#include "meet-in-the-middle/equal_teams.hpp"
#include "meet-in-the-middle/four_arrays.hpp"
#include "meet-in-the-middle/two_way_bfs.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

vector<string> prefixReversals(const string& u) {
    vector<string> out;
    for (size_t k = 2; k <= u.size(); k++) {
        string v = u;
        reverse(v.begin(), v.begin() + k);
        out.push_back(v);
    }
    return out;
}

int main() {
    mt19937_64 rng(5);
    auto R = [&](ll lo, ll hi) { return lo + (ll)(rng() % (hi - lo + 1)); };
    for (int it = 0; it < 6000; it++) {
        int n = R(0, 10), V = it % 2 ? 5 : 100;
        vector<ll> a(n);
        for (auto& x : a) x = R(-V, V);
        ll S = R(0, 3 * V), best = LLONG_MIN, diff = LLONG_MAX;
        vector<ll> all;
        for (int m = 0; m < 1 << n; m++) {
            ll s = 0, tot = 0;
            for (int i = 0; i < n; i++) { tot += a[i]; if (m >> i & 1) s += a[i]; }
            all.push_back(s);
            if (s <= S) best = max(best, s);
            if (2 * __builtin_popcount(m) == n) diff = min(diff, abs(2 * s - tot));
        }
        sort(all.begin(), all.end());
        CHECK(all == sortedSubsetSums(a));
        CHECK(best == bestSubsetSum(a, S));
        if (n % 2 == 0) CHECK(diff == equalTeams(a));
        vector<ll> q[4];
        for (auto& v : q) { v.resize(R(0, 6)); for (auto& x : v) x = R(-6, 6); }
        ll cnt = 0, T = R(-10, 10);
        for (ll x : q[0]) for (ll y : q[1]) for (ll z : q[2]) for (ll w : q[3]) cnt += x + y + z + w == T;
        CHECK(cnt == countFour(q[0], q[1], q[2], q[3], T));
    }
    CHECK(bestSubsetSum({3, 10, 14, 5, 8, 20}, 32) == 32);
    CHECK(equalTeams({1, 4, 6, 9}) == 0);
    CHECK(countFour({1, 3}, {3, 5}, {-4, 0}, {-3, 1}, 3) == 4);
    // random undirected graphs, including unreachable targets
    for (int it = 0; it < 4000; it++) {
        int n = R(1, 12), m = R(0, 14);
        vector<vector<int>> g(n);
        for (int e = 0; e < m; e++) { int u = R(0, n - 1), v = R(0, n - 1); g[u].push_back(v), g[v].push_back(u); }
        auto nb = [&](const string& u) { vector<string> o; for (int v : g[u[0] - 'a']) o.push_back(string(1, 'a' + v)); return o; };
        vector<int> d(n, -1);
        deque<int> q = {0};
        d[0] = 0;
        while (!q.empty()) { int u = q.front(); q.pop_front(); for (int v : g[u]) if (d[v] < 0) d[v] = d[u] + 1, q.push_back(v); }
        for (int t = 0; t < n; t++) CHECK(twoWayBfs("a", string(1, 'a' + t), nb) == d[t]);
    }
    // every arrangement of 6 symbols against plain BFS
    map<string, int> d = {{"123456", 0}};
    deque<string> q = {"123456"};
    while (!q.empty()) {
        string u = q.front(); q.pop_front();
        for (auto& v : prefixReversals(u)) if (!d.count(v)) d[v] = d[u] + 1, q.push_back(v);
    }
    CHECK(d.size() == 720);
    for (auto& [s, x] : d) CHECK(twoWayBfs(s, "123456", prefixReversals) == x);
    CHECK(twoWayBfs("3142", "1234", prefixReversals) == 4);
    auto T = [&](const char* s) {
        static auto t0 = chrono::steady_clock::now();
        auto t = chrono::steady_clock::now();
        cerr << s << " " << chrono::duration<double>(t - t0).count() << "\n", t0 = t;
    };
    T("start");
    vector<ll> a(40);
    for (auto& x : a) x = R(1, 1000000000000LL);
    bestSubsetSum(a, 10000000000000LL); T("40 numbers");
    a.resize(36); equalTeams(a); T("36 teams");
    vector<ll> A(2000), B(2000), C(2000), D(2000);
    for (auto* v : {&A, &B, &C, &D}) for (auto& x : *v) x = R(-1000000, 1000000);
    countFour(A, B, C, D, 0); T("4 x 2000");
    cerr << twoWayBfs("8371A25946", "123456789A", prefixReversals) << "\n"; T("bfs 10");
}
