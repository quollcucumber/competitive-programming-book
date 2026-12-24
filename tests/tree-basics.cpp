#include "tree-basics/rooted.hpp"
#include "tree-basics/diameter.hpp"
#include "tree-basics/centroid.hpp"
#include "tree-basics/isomorphism.hpp"
#include "tree-basics/tree_hash.hpp"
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

bool isoRooted(const Graph& a, int x, int px, const Graph& b, int y, int py) {
    vector<int> s, t;
    for (int c : a[x]) if (c != px) s.push_back(c);
    for (int c : b[y]) if (c != py) t.push_back(c);
    if (s.size() != t.size()) return false;
    sort(t.begin(), t.end());
    do {
        bool ok = true;
        for (int i = 0; i < (int)s.size() && ok; i++) ok = isoRooted(a, s[i], x, b, t[i], y);
        if (ok) return true;
    } while (next_permutation(t.begin(), t.end()));
    return false;
}

int main() {
    ShapeTable shapes;
    for (int it = 0; it < 12000; it++) {
        int n = rnd(1, 12), root = rnd(0, n - 1);
        Graph g = randomTree(n, it % 6);
        Slow s(g);
        RootedTree t(g, root);
        vector<int> place(n);
        CHECK((int)t.order.size() == n);
        for (int i = 0; i < n; i++) place[t.order[i]] = i;
        for (int v = 0; v < n; v++) {
            CHECK(t.depth[v] == s.d[root][v]);
            CHECK(t.size[v] == (int)s.subtree(root, v).size());
            CHECK(t.parent[v] == (v == root ? -1 : s.nxt[v][root]));
            if (v != root) CHECK(place[t.parent[v]] < place[v]);
        }
        int dia = 0, rad = n;
        vector<int> ecc(n), centre, centroid;
        for (int v = 0; v < n; v++) {
            ecc[v] = *max_element(s.d[v].begin(), s.d[v].end());
            dia = max(dia, ecc[v]), rad = min(rad, ecc[v]);
        }
        auto p = diameterPath(g);
        CHECK((int)p.size() == dia + 1 && s.path(p[0], p.back()) == p);
        for (int v = 0; v < n; v++) {
            CHECK(ecc[v] == max(s.d[v][p[0]], s.d[v][p.back()]));   // claim in the text
            if (ecc[v] == rad) centre.push_back(v);
            int big = 0;
            map<int, int> piece;
            for (int w = 0; w < n; w++) if (w != v) big = max(big, ++piece[s.nxt[v][w]]);
            if (2 * big <= n) centroid.push_back(v);
        }
        auto c = centres(g);
        sort(c.begin(), c.end());
        CHECK(c == centre);
        CHECK(centroids(g) == centroid);
        vector<ll> sum(n);
        for (int v = 0; v < n; v++) sum[v] = accumulate(s.d[v].begin(), s.d[v].end(), 0LL);
        for (int v = 0; v < n; v++)
            CHECK((sum[v] == *min_element(sum.begin(), sum.end())) == (bool)count(centroid.begin(), centroid.end(), v));

        int m = rnd(1, 7);
        Graph a = randomTree(m, rnd(0, 5)), b = randomTree(m, rnd(0, 5));
        auto ha = subtreeHashes(a, 0), hb = subtreeHashes(b, 0);
        bool same0 = isoRooted(a, 0, -1, b, 0, -1), same = false;
        for (int r = 0; r < m; r++) same |= isoRooted(a, 0, -1, b, r, -1);
        CHECK((shapes.rooted(a, 0) == shapes.rooted(b, 0)) == same0);
        CHECK((ha[0] == hb[0]) == same0);
        CHECK((shapes.unrooted(a) == shapes.unrooted(b)) == same);
        CHECK(shapes.unrooted(g) == shapes.unrooted(randomTree(1, 0)) || n > 1);
    }
    // Number of unrooted trees on n vertices: 1 1 1 2 3 6 11 23 47
    vector<int> known{0, 1, 1, 1, 2, 3, 6, 11, 23};
    for (int n = 1; n <= 8; n++) {
        set<vector<int>> kinds;
        int total = 1;
        for (int i = 1; i < n; i++) total *= i;
        for (int code = 0; code < total; code++) {
            Graph g(n);
            for (int i = 1, c = code; i < n; c /= i, i++) g[i].push_back(c % i), g[c % i].push_back(i);
            kinds.insert(shapes.unrooted(g));
        }
        CHECK((int)kinds.size() == known[n]);
    }
    for (int kind = 0; kind < 6; kind++) {
        double t0 = now();
        Graph g = randomTree(200000, kind);
        double t1 = now();
        ShapeTable big;
        CHECK(diameterPath(g).size() >= 2 && centres(g).size() && centroids(g).size());
        CHECK(big.unrooted(g).size() && subtreeHashes(g, 0).size() == 200000);
        cerr << "big kind " << kind << ": " << now() - t1 << " s (gen " << t1 - t0 << ")\n";
        CHECK(now() - t1 < 4);
    }
}
