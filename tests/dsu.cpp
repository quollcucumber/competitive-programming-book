#include "dsu/dsu.hpp"
#include "dsu/weighted_dsu.hpp"
#include "dsu/rollback_dsu.hpp"
#include "dsu/reverse_time.hpp"
#include "dsu/next_alive.hpp"
#include "dsu/two_sides.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// component labels by repeated relabelling
vector<int> labels(int n, const vector<pair<int, int>>& e) {
    vector<int> c(n);
    iota(c.begin(), c.end(), 0);
    for (auto [u, v] : e) { int x = c[u], y = c[v]; for (int& z : c) if (z == x) z = y; }
    return c;
}
int main() {
    mt19937 rng(11);
    auto rnd = [&](int n) { return (int)(rng() % n); };
    for (int it = 0; it < 10000; it++) {
        int n = 1 + rnd(9), m = rnd(14);
        DSU d(n);
        RollbackDSU r(n);
        WeightedDSU w(n);
        vector<pair<int, int>> e;
        // weighted reference: list of accepted facts, checked by BFS
        vector<vector<pair<int, long long>>> g(n);
        auto dist = [&](int a, int b) -> optional<long long> {
            vector<optional<long long>> x(n);
            x[a] = 0;
            queue<int> q; q.push(a);
            while (!q.empty()) { int u = q.front(); q.pop(); for (auto [v, c] : g[u]) if (!x[v]) { x[v] = *x[u] + c; q.push(v); } }
            return x[b];
        };
        struct State { vector<int> parent, size; int snap; };
        vector<State> st;
        for (int i = 0; i < m; i++) {
            int a = rnd(n), b = rnd(n);
            auto c = labels(n, e);
            CHECK(d.unite(a, b) == (c[a] != c[b]));
            e.push_back({a, b});
            c = labels(n, e);
            CHECK(d.components == (int)set<int>(c.begin(), c.end()).size());
            for (int u = 0; u < n; u++) {
                CHECK(d.size[d.find(u)] == count(c.begin(), c.end(), c[u]));
                for (int v = 0; v < n; v++) CHECK(d.same(u, v) == (c[u] == c[v]));
            }
            a = rnd(n); b = rnd(n);
            long long t = rnd(7) - 3;
            auto known = dist(a, b);
            CHECK(w.tell(a, b, t) == (!known || *known == t));
            if (!known) { g[a].push_back({b, t}); g[b].push_back({a, -t}); }
            for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
                auto k = dist(u, v);
                CHECK(w.same(u, v) == k.has_value());
                if (k) CHECK(w.diff(u, v) == *k);
            }
            if (rnd(3) == 0 && !st.empty()) {
                int k = rnd(st.size());
                r.rollback(st[k].snap);
                CHECK(r.parent == st[k].parent && r.size == st[k].size);
                st.resize(k);
            } else {
                st.push_back({r.parent, r.size, r.snapshot()});
                int u = rnd(n), v = rnd(n);
                bool diff = r.find(u) != r.find(v);
                CHECK(r.unite(u, v) == diff && r.find(u) == r.find(v));
            }
        }
        {   // two sides, against all 2^n assignments that satisfy the accepted facts
            int k = 1 + rnd(6);
            TwoSides ts(k);
            vector<int> ok;
            for (int x = 0; x < 1 << k; x++) ok.push_back(x);
            for (int q = 0; q < 10; q++) {
                int a = rnd(k), b = rnd(k), t = rnd(2);
                vector<int> keep;
                for (int x : ok) if (((x >> a ^ x >> b) & 1) == t) keep.push_back(x);
                CHECK(ts.tell(a, b, t) == !keep.empty());
                if (!keep.empty()) ok = keep;
                for (int u = 0; u < k; u++) for (int v = 0; v < k; v++) {
                    bool can[2] = {false, false};
                    for (int x : ok) can[(x >> u ^ x >> v) & 1] = true;
                    CHECK(ts.known(u, v) == (can[0] && can[1] ? -1 : can[1]));
                }
            }
        }
        vector<int> order(e.size());
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        order.resize(rnd(order.size() + 1));
        auto res = componentsDuringRemoval(n, e, order);
        CHECK(res.size() == order.size() + 1);
        for (size_t k = 0; k <= order.size(); k++) {
            vector<pair<int, int>> left;
            for (int i = 0; i < (int)e.size(); i++) if (find(order.begin(), order.begin() + k, i) == order.begin() + k) left.push_back(e[i]);
            auto c = labels(n, left);
            CHECK(res[k] == (int)set<int>(c.begin(), c.end()).size());
        }
        NextAlive na(n);
        vector<char> alive(n + 1, 1);
        for (int q = 0; q < 30; q++) {
            int i = rnd(n);
            if (alive[i] && rnd(2)) { na.remove(i); alive[i] = 0; }
            i = rnd(n + 1);
            int j = i;
            while (!alive[j]) j++;
            CHECK(na.next(i) == j);
        }
        vector<array<int, 3>> s(rnd(6));
        vector<int> col(n, 0);
        for (auto& x : s) {
            int l = rnd(n + 1), h = l + rnd(n - l + 1);
            x = {l, h, 1 + rnd(5)};
            for (int i = l; i < h; i++) col[i] = x[2];
        }
        CHECK(finalColours(n, s) == col);
    }
    const int N = 1000000;
    DSU d(N);
    RollbackDSU r(N);
    WeightedDSU w(N);
    for (int len = 1; len < N; len *= 2) for (int i = 0; i + len < N; i += 2 * len) {  // deepest trees
        d.unite(i + len - 1, i + len); r.unite(i, i + len); w.tell(i, i + len, len);
    }
    for (int i = 0; i < N; i++) {
        CHECK(d.same(i, rnd(N)) && r.find(i) == r.find(0) && w.diff(0, i) == i);
    }
    CHECK(d.components == 1);
    r.rollback(0);
    for (int i = 0; i < N; i++) CHECK(r.find(i) == i);
    NextAlive na(N);
    for (int i = N - 1; i >= 0; i--) na.remove(i);
    CHECK(na.next(0) == N);
    vector<array<int, 3>> s(N, {0, N, 7});
    CHECK(finalColours(N, s) == vector<int>(N, 7));
}
