#include "topological-sort/kahn.hpp"
#include "topological-sort/dfs_order.hpp"
#include "topological-sort/dag_dp.hpp"
#include <pthread.h>
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// Deep recursion needs more than the default 8 MB stack of a local shell.
void withBigStack(void (*f)()) {
    static void (*job)();
    job = f;
    pthread_attr_t a;
    pthread_attr_init(&a);
    pthread_attr_setstacksize(&a, 512u << 20);
    pthread_t t;
    CHECK(pthread_create(&t, &a, [](void*) -> void* { job(); return nullptr; }, nullptr) == 0);
    pthread_join(t, nullptr);
}

bool isOrder(const vector<vector<int>>& adj, const vector<int>& o) {
    int n = adj.size();
    if ((int)o.size() != n) return false;
    vector<int> pos(n, -1);
    for (int i = 0; i < n; i++) pos[o[i]] = i;
    for (int u = 0; u < n; u++) {
        if (pos[u] < 0) return false;
        for (int v : adj[u]) if (pos[u] >= pos[v]) return false;
    }
    return true;
}

void run() {
    mt19937 rng(2);
    int dags = 0;
    for (int it = 0; it < 40000; it++) {
        int n = rng() % 8, m = n ? rng() % 14 : 0;
        bool force = rng() % 2;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        shuffle(p.begin(), p.end(), rng);
        vector<vector<int>> adj(n);
        vector<vector<char>> r(n, vector<char>(n, 0));
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            if (force) { if (u == v) continue; if (p[u] > p[v]) swap(u, v); }
            adj[u].push_back(v);
            r[u][v] = 1;
        }
        auto edge = r;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) r[i][j] |= r[i][k] & r[k][j];
        bool cyc = false;
        for (int i = 0; i < n; i++) cyc |= r[i][i];
        auto o = topologicalOrder(adj);
        DfsOrder d(adj);
        CHECK(isOrder(adj, o) == !cyc);
        CHECK(d.cycle.empty() == !cyc);
        if (cyc) {
            CHECK(d.order.empty());
            int k = d.cycle.size();
            CHECK((int)set<int>(d.cycle.begin(), d.cycle.end()).size() == k);
            for (int i = 0; i < k; i++) CHECK(edge[d.cycle[i]][d.cycle[(i + 1) % k]]);
            set<int> got(o.begin(), o.end());
            CHECK(got.size() == o.size());
            for (int v = 0; v < n; v++) {  // missing = on a cycle or reachable from one
                bool bad = false;
                for (int c = 0; c < n; c++) bad |= r[c][c] && (c == v || r[c][v]);
                CHECK(bad == !got.count(v));
            }
            continue;
        }
        dags++;
        CHECK(isOrder(adj, d.order));
        vector<long long> dur(n);
        for (auto& x : dur) x = rng() % 5;
        // brute force: enumerate all paths
        vector<long long> best(n, 0);
        vector<vector<long long>> cnt(n, vector<long long>(n, 0));
        for (int s = 0; s < n; s++) {
            function<void(int, long long)> go = [&](int u, long long t) {
                t += dur[u];
                best[u] = max(best[u], t);
                cnt[s][u]++;
                for (int v : adj[u]) go(v, t);
            };
            go(s, 0);
        }
        for (auto& ord : {o, d.order}) {
            auto sch = earliestFinish(adj, ord, dur);
            CHECK(sch.finish == best);
            long long tot = 0, mx = 0;
            for (int v : sch.critical) tot += dur[v];
            for (auto x : best) mx = max(mx, x);
            CHECK(tot == mx && (n == 0) == sch.critical.empty());
            for (int i = 0; i + 1 < (int)sch.critical.size(); i++) CHECK(edge[sch.critical[i]][sch.critical[i + 1]]);
            for (int s = 0; s < n; s++) {
                CHECK(countPaths(adj, ord, s, 1000000007) == cnt[s]);
                auto c3 = countPaths(adj, ord, s, 3);
                for (int v = 0; v < n; v++) CHECK(c3[v] == cnt[s][v] % 3);
            }
        }
    }
    CHECK(dags > 10000);
    // Example in the text.
    vector<vector<int>> g{{2}, {0, 4}, {}, {4}, {2, 5}, {}};
    CHECK((topologicalOrder(g) == vector<int>{1, 3, 0, 4, 2, 5}));
    CHECK((DfsOrder(g).order == vector<int>{3, 1, 4, 5, 0, 2}));
    auto s = earliestFinish(g, topologicalOrder(g), {2, 2, 2, 3, 4, 1});
    CHECK((s.finish == vector<long long>{4, 2, 9, 3, 7, 8} && s.critical == vector<int>{3, 4, 2}));
    CHECK((countPaths(g, topologicalOrder(g), 1, 1000) == vector<long long>{1, 1, 2, 0, 1, 1}));
    // Large.
    int n = 200000;
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++) adj[i - 1].push_back(i);
    for (int i = 0; i < 1000000; i++) {
        int u = rng() % n, v = rng() % n;
        if (u != v) adj[min(u, v)].push_back(max(u, v));
    }
    auto o = topologicalOrder(adj);
    CHECK(isOrder(adj, o) && isOrder(adj, DfsOrder(adj).order));
    CHECK(earliestFinish(adj, o, vector<long long>(n, 1000000000)).finish[n - 1] == 200000LL * 1000000000);
    adj[n - 1].push_back(0);
    CHECK(topologicalOrder(adj).empty() && !DfsOrder(adj).cycle.empty());
}

int main() { withBigStack(run); }
