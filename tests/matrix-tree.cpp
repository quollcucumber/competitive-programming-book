#include "matrix-tree/spanning_trees.hpp"
#include "matrix-tree/lgv.hpp"
#include "matrix-tree/prufer.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

bool isTree(int n, const vector<pair<int, int>>& edges) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    function<int(int)> find = [&](int v) { return p[v] == v ? v : p[v] = find(p[v]); };
    for (auto [u, v] : edges) {
        if (find(u) == find(v)) return false;
        p[find(u)] = find(v);
    }
    return (int)edges.size() == n - 1;
}

int main() {
    mt19937_64 rng(8);
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % 5, m = rng() % 9;
        vector<Arc> e;
        for (int i = 0; i < m; i++) e.push_back({(int)(rng() % n), (int)(rng() % n), (long long)(rng() % 4)});
        long long undirected = 0, into = 0, outOf = 0;
        int root = rng() % n;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (__builtin_popcount(mask) != n - 1) continue;
            vector<pair<int, int>> chosen;
            long long prod = 1;
            vector<int> leave(n, 0), enter(n, 0);
            for (int i = 0; i < m; i++) if (mask >> i & 1) {
                chosen.push_back({e[i].from, e[i].to});
                prod *= e[i].weight;
                leave[e[i].from]++, enter[e[i].to]++;
            }
            if (!isTree(n, chosen)) continue;
            undirected += prod;
            // A tree leads into root exactly when every other vertex has one arc leaving it.
            bool in = true, out = true;
            for (int v = 0; v < n; v++) in &= leave[v] == (v != root), out &= enter[v] == (v != root);
            into += in * prod;
            outOf += out * prod;
        }
        CHECK(spanningTrees(n, e) == undirected);
        CHECK(treesInto(n, e, root) == into);
        CHECK(treesOutOf(n, e, root) == outOf);
    }
    for (int n = 2; n <= 7; n++) {  // Cayley, codes both ways, and every code once
        long long total = 1;
        for (int i = 0; i < n - 2; i++) total *= n;
        vector<Arc> complete;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) complete.push_back({i, j, 1});
        CHECK(spanningTrees(n, complete) == total);
        set<set<pair<int, int>>> trees;
        for (long long t = 0; t < total; t++) {
            vector<int> code(n - 2);
            long long x = t;
            for (auto& c : code) c = x % n, x /= n;
            auto edges = codeToTree(code);
            CHECK(isTree(n, edges));
            vector<vector<int>> adj(n);
            set<pair<int, int>> key;
            for (auto [u, v] : edges) {
                adj[u].push_back(v), adj[v].push_back(u);
                key.insert({min(u, v), max(u, v)});
            }
            trees.insert(key);
            CHECK(treeToCode(adj) == code);
            // the slow definition: remove the smallest leaf n-2 times
            vector<int> slow, deg(n);
            vector<bool> gone(n, false);
            for (int v = 0; v < n; v++) deg[v] = adj[v].size();
            while ((int)slow.size() < n - 2) {
                int leaf = 0;
                while (gone[leaf] || deg[leaf] != 1) leaf++;
                gone[leaf] = true;
                for (int to : adj[leaf]) if (!gone[to]) slow.push_back(to), deg[to]--;
            }
            CHECK(slow == code);
        }
        CHECK((long long)trees.size() == total);
    }
    for (int it = 0; it < 4000; it++) {  // LGV on random DAGs, all path families listed
        int n = 2 + rng() % 6, k = 1 + rng() % min(3, n / 2);
        vector<vector<int>> next(n);
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++)
            for (int c = rng() % 3 % 2 + (rng() % 5 == 0); c > 0; c--) next[i].push_back(j);
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        shuffle(id.begin(), id.end(), rng);
        vector<int> s(id.begin(), id.begin() + k), t;
        for (int i = 0; i < k; i++) t.push_back(it % 2 ? id[k + i] : id[rng() % n]);
        sort(t.begin(), t.end());
        if (unique(t.begin(), t.end()) != t.end()) continue;
        shuffle(t.begin(), t.end(), rng);
        long long want = 0;
        vector<int> perm(k);
        iota(perm.begin(), perm.end(), 0);
        do {
            int inv = 0;
            for (int i = 0; i < k; i++) for (int j = 0; j < i; j++) inv += perm[j] > perm[i];
            long long families = 0;
            vector<bool> used(n, false);
            function<void(int, int)> walk = [&](int i, int v) {
                if (used[v]) return;
                used[v] = true;
                if (v == t[perm[i]]) {
                    if (i + 1 == k) families++;
                    else walk(i + 1, s[i + 1]);
                }
                for (int to : next[v]) walk(i, to);
                used[v] = false;
            };
            walk(0, s[0]);
            want += inv % 2 ? -families : families;
        } while (next_permutation(perm.begin(), perm.end()));
        CHECK(disjointPaths(next, s, t) == (want % MOD + MOD) % MOD);
    }
    {
        int n = 500;
        vector<Arc> complete;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) complete.push_back({i, j, 1});
        CHECK(spanningTrees(n, complete) == power(n, n - 2));
        int big = 1000000;
        vector<int> code(big - 2);
        for (auto& c : code) c = rng() % big;
        vector<vector<int>> adj(big);
        for (auto [u, v] : codeToTree(code)) adj[u].push_back(v), adj[v].push_back(u);
        CHECK(treeToCode(adj) == code);
    }
}
