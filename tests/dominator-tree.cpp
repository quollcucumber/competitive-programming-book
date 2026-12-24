#include "dominator-tree/dag.hpp"
#include "dominator-tree/lengauer_tarjan.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

vector<int> brute(const vector<vector<int>>& adj, int root) {
    int n = adj.size();
    auto reach = [&](int banned) {
        vector<char> seen(n, 0); vector<int> q;
        if (root != banned) q.push_back(root), seen[root] = 1;
        for (size_t i = 0; i < q.size(); i++) for (int u : adj[q[i]]) if (u != banned && !seen[u]) seen[u] = 1, q.push_back(u);
        return seen;
    };
    auto all = reach(-1);
    vector<vector<char>> r; vector<int> count(n, 0), idom(n, -1);
    for (int d = 0; d < n; d++) r.push_back(reach(d));
    auto dom = [&](int d, int v) { return all[v] && !r[d][v]; };
    for (int v = 0; v < n; v++) for (int d = 0; d < n; d++) count[v] += dom(d, v);
    for (int v = 0; v < n; v++) if (all[v]) { if (v == root) idom[v] = v; else
        for (int d = 0; d < n; d++) if (d != v && dom(d, v) && count[d] == count[v] - 1) idom[v] = d; }
    return idom;
}
int main() {
    mt19937 rng(3);
    for (int it = 0; it < 60000; it++) {
        int n = rng() % 9 + 1, m = rng() % (3 * n), root = rng() % n;
        vector<vector<int>> adj(n), dag(n), pred(n);
        vector<int> order(n), pos(n);
        iota(order.begin(), order.end(), 0); shuffle(order.begin(), order.end(), rng);
        for (int i = 0; i < n; i++) pos[order[i]] = i;
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n;
            adj[u].push_back(v);
            if (pos[u] > pos[v]) swap(u, v);
            if (u != v) dag[u].push_back(v), pred[v].push_back(u);
        }
        CHECK(DominatorTree(adj, root).idom == brute(adj, root));
        CHECK(dagDominators(pred, order, root) == brute(dag, root));
        CHECK(DominatorTree(dag, root).idom == brute(dag, root));
    }
    int n = 200000;
    vector<vector<int>> chain(n), rnd(n), pred(n);
    vector<int> order(n); iota(order.begin(), order.end(), 0);
    for (int i = 0; i + 1 < n; i++) { chain[i].push_back(i + 1); if (i) chain[i].push_back(rng() % i); if (i + 3 < n && i % 3 == 0) chain[i].push_back(i + 3); }
    for (int v = 1; v < n; v++) for (int k = 0; k < 3; k++) { int u = v - 1 - rng() % min(v, 50); rnd[u].push_back(v); pred[v].push_back(u); }
    TIMED("chain 2e5", 2, DominatorTree(chain, 0));
    vector<int> a, b;
    TIMED("LT 2e5", 2, a = DominatorTree(rnd, 0).idom);
    TIMED("dag 2e5", 2, b = dagDominators(pred, order, 0));
    CHECK(a == b);
}
