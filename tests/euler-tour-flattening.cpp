#include "euler-tour-flattening/tour.hpp"
#include "euler-tour-flattening/fenwick.hpp"
#include "euler-tour-flattening/subtree.hpp"
#include "euler-tour-flattening/vertex_add_path_sum.hpp"
#include "euler-tour-flattening/path_add_subtree_sum.hpp"
#include "euler-tour-flattening/subtree_add_path_sum.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
typedef vector<vector<int>> Graph;
mt19937_64 rng(20261224);
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (unsigned long long)(hi - lo + 1)); }

// kind 0: random parents, 1: path, 2: star, 3: long and thin, 4: caterpillar, 5: binary
Graph randomTree(int n, int kind, vector<array<int, 2>>* edges = nullptr) {
    vector<int> name(n);
    iota(name.begin(), name.end(), 0);
    shuffle(name.begin(), name.end(), rng);
    Graph g(n);
    vector<array<int, 2>> e;
    for (int i = 1; i < n; i++) {
        int p = kind == 1 ? i - 1 : kind == 2 ? 0 : kind == 3 ? rnd(max(0, i - 3), i - 1)
              : kind == 4 ? (i % 2 ? max(0, i - 2) : i - 1) : kind == 5 ? (i - 1) / 2 : rnd(0, i - 1);
        e.push_back({name[i], name[p]});
    }
    shuffle(e.begin(), e.end(), rng);
    for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
    if (edges) *edges = e;
    return g;
}

// All pairs distances and the next step nxt[u][v] from u towards v, by BFS from everywhere.
struct Slow {
    int n; Graph d, nxt;
    Slow(const Graph& g) : n(g.size()), d(n, vector<int>(n, -1)), nxt(n, vector<int>(n, -1)) {
        for (int s = 0; s < n; s++) {
            vector<int> q{s};
            d[s][s] = 0, nxt[s][s] = s;
            for (int i = 0; i < (int)q.size(); i++) for (int w : g[q[i]]) if (d[s][w] < 0)
                d[s][w] = d[s][q[i]] + 1, nxt[w][s] = q[i], q.push_back(w);
        }
    }
    vector<int> path(int u, int v) const {
        vector<int> p{u};
        while (u != v) p.push_back(u = nxt[u][v]);
        return p;
    }
    bool above(int root, int a, int v) const { return d[root][a] + d[a][v] == d[root][v]; }
    int lca(int root, int u, int v) const {
        for (int x : path(u, root)) if (above(root, x, v)) return x;
        return -1;
    }
    vector<int> subtree(int root, int v) const {
        vector<int> s;
        for (int x = 0; x < n; x++) if (above(root, v, x)) s.push_back(x);
        return s;
    }
};
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 12), root = rnd(0, n - 1);
        Graph g = randomTree(n, it % 6);
        Slow s(g);
        Tour t(g, root);
        for (int v = 0; v < n; v++) {
            vector<int> sub(t.vertexAt.begin() + t.in[v], t.vertexAt.begin() + t.out[v]);
            sort(sub.begin(), sub.end());
            CHECK(sub == s.subtree(root, v));
            CHECK(t.depth[v] == s.d[root][v] && t.parent[v] == (v == root ? -1 : s.nxt[v][root]));
            for (int a = 0; a < n; a++) CHECK(t.isAncestor(a, v) == s.above(root, a, v));
        }
        VertexAddSubtreeSum A(t);
        SubtreeAddVertexGet B(t);
        VertexAddPathSum C(t);
        PathAddSubtreeSum D(t);
        SubtreeAddPathSum E(t);
        vector<ll> pt(n, 0), sb(n, 0), pa(n, 0);  // vertex adds, subtree adds, path adds
        for (int q = 0; q < 15; q++) {
            int u = rnd(0, n - 1), v = rnd(0, n - 1), l = s.lca(root, u, v);
            ll x = rnd(-10, 10);
            pt[v] += x, A.add(v, x), C.add(v, x);
            for (int y : s.subtree(root, u)) sb[y] += x;
            B.addSubtree(u, x), E.addSubtree(u, x);
            for (int y : s.path(u, v)) pa[y] += x;
            D.addPath(u, v, l, x);
            u = rnd(0, n - 1), v = rnd(0, n - 1), l = s.lca(root, u, v);
            ll ps = 0, ss = 0, ds = 0, es = 0;
            for (int y : s.subtree(root, v)) ss += pt[y], ds += pa[y];
            for (int y : s.path(u, v)) ps += pt[y], es += sb[y];
            CHECK(A.subtreeSum(v) == ss && C.pathSum(u, v, l) == ps);
            CHECK(B.get(v) == sb[v] && D.get(v) == pa[v]);
            CHECK(D.subtreeSum(v) == ds && E.pathSum(u, v, l) == es);
        }
    }
    for (int n = 0; n < 12; n++) {
        Fenwick f(n);
        vector<ll> a(n + 1, 0);
        for (int q = 0; q < 100; q++) {
            int i = rnd(0, n); ll x = rnd(-100, 100);
            f.add(i, x), a[i] += x;
            for (int j = 0; j <= n; j++) CHECK(f.before(j) == accumulate(a.begin(), a.begin() + j, 0LL));
        }
    }
    for (int kind = 0; kind < 6; kind++) {
        int n = 200000;
        Graph g = randomTree(n, kind);
        double t0 = now();
        Tour t(g, 0);
        VertexAddSubtreeSum A(t);
        VertexAddPathSum C(t);
        PathAddSubtreeSum D(t);
        SubtreeAddPathSum E(t);
        ll total = 0, sum = 0;
        for (int q = 0; q < 200000; q++) {
            int v = rnd(0, n - 1); ll x = rnd(0, 100);
            total += x;
            A.add(v, x), C.add(v, x), D.addPath(v, 0, 0, x), E.addSubtree(v, x);
            CHECK(A.subtreeSum(0) == total && D.get(0) == total);
            sum += C.pathSum(v, 0, 0) + D.subtreeSum(v) + E.pathSum(v, 0, 0);
        }
        CHECK(sum > 0);
        cerr << "big kind " << kind << ": " << now() - t0 << " s\n";
        CHECK(now() - t0 < 4);
    }
}
