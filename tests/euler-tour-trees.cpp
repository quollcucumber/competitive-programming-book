#include "euler-tour-trees/sequence.hpp"
#include "euler-tour-trees/ett.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
mt19937 rng(3);

int main() {
    for (int it = 0; it < 3000; it++) {                  // bare sequences
        SequencePool s;
        vector<vector<int>> seq;
        vector<ll> val(1); vector<int> real(1);
        int n = 1 + rng() % 9;
        for (int i = 1; i <= n; i++) {
            val.push_back(rng() % 10); real.push_back(rng() % 2);
            CHECK(s.newNode(val[i], real[i]) == i); seq.push_back({i});
        }
        for (int q = 0; q < 40; q++) {
            int i = rng() % seq.size(), j = rng() % seq.size();
            if (rng() % 2 && i != j) {
                s.merge(s.root(seq[i][0]), s.root(seq[j][0]));
                seq[i].insert(seq[i].end(), seq[j].begin(), seq[j].end()); seq.erase(seq.begin() + j);
            } else {
                int k = rng() % seq[i].size(); bool f = rng() % 2; int x = seq[i][k];
                auto [a, b] = s.split(x, f);
                vector<int> A(seq[i].begin(), seq[i].begin() + k + f), B(seq[i].begin() + k + f, seq[i].end());
                CHECK((a == 0) == A.empty()); CHECK((b == 0) == B.empty());
                if (a) CHECK(s.root(A[0]) == a);
                if (b) CHECK(s.root(B[0]) == b);
                seq.erase(seq.begin() + i);
                if (a) seq.push_back(A);
                if (b) seq.push_back(B);
            }
            int c = rng() % seq.size(); ll add = rng() % 5;
            s.apply(s.root(seq[c][0]), add);
            for (int x : seq[c]) if (real[x]) val[x] += add;
            for (auto& v : seq) {
                ll sum = 0; for (int x : v) sum += val[x];
                CHECK(s.t[s.root(v[rng() % v.size()])].sum == sum);
            }
        }
    }
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % 9;
        EulerTourForest f(n);
        vector<set<int>> adj(n + 1);
        vector<ll> val(n + 1);
        auto reach = [&](int v, int ban) {
            vector<int> r = {v}; vector<char> in(n + 1); in[v] = 1; if (ban) in[ban] = 1;
            for (size_t i = 0; i < r.size(); i++) for (int y : adj[r[i]]) if (!in[y]) in[y] = 1, r.push_back(y);
            return r;
        };
        for (int q = 0; q < 60; q++) {
            int u = 1 + rng() % n, v = 1 + rng() % n, k = rng() % 7; ll x = (int)(rng() % 21) - 10;
            auto c = reach(u, 0);
            bool con = count(c.begin(), c.end(), v);
            CHECK(f.connected(u, v) == con);
            ll sum = 0; for (int y : c) sum += val[y];
            CHECK(f.treeSum(u) == sum);
            if (k < 3) { CHECK(f.link(u, v) == !con); if (!con) adj[u].insert(v), adj[v].insert(u); }
            if (k == 3) { CHECK(f.cut(u, v) == (bool)adj[u].count(v)); adj[u].erase(v); adj[v].erase(u); }
            if (k == 4) f.add(v, x), val[v] += x;
            if (k == 5) { f.treeAdd(u, x); for (int y : c) val[y] += x; }
            if (k == 6 && !adj[u].empty()) {
                v = *next(adj[u].begin(), rng() % adj[u].size());
                auto part = reach(v, u);
                f.subtreeAdd(v, u, x);
                sum = 0; for (int y : part) val[y] += x, sum += val[y];
                CHECK(f.subtreeSum(v, u) == sum);
            }
        }
    }
    for (int kind = 0; kind < 3; kind++) {
        auto t0 = chrono::steady_clock::now();
        int n = 200000;
        EulerTourForest f(n);
        vector<int> par(n + 1);
        for (int i = 2; i <= n; i++) {
            par[i] = kind == 0 ? i - 1 : kind == 1 ? 1 : 1 + rng() % (i - 1);
            CHECK(f.link(i, par[i]));
        }
        ll total = 0;
        for (int q = 0; q < 200000; q++) {
            int v = 2 + rng() % (n - 1);
            f.add(v, q); total += q;
            if (q % 2) {
                CHECK(f.cut(v, par[v]));
                CHECK(!f.connected(v, par[v]));
                CHECK(f.link(v, par[v]));
            } else CHECK(f.subtreeSum(v, par[v]) + f.subtreeSum(par[v], v) == total);
        }
        double x = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << "kind " << kind << " " << x << "\n";
        CHECK(x < 8);
    }
}
