#include "bridges-articulation/bridges.hpp"
#include "bridges-articulation/bridge_tree.hpp"
#include "bridges-articulation/cut_vertices.hpp"
#include "bridges-articulation/block_cut_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using Edges = vector<pair<int, int>>;

// component labels after deleting one edge and/or one vertex
vector<int> label(int n, const Edges& e, int noEdge, int noVertex) {
    vector<int> c(n);
    iota(c.begin(), c.end(), 0);
    for (int r = 0; r < n; r++)
        for (int i = 0; i < (int)e.size(); i++) {
            auto [a, b] = e[i];
            if (i == noEdge || a == noVertex || b == noVertex) continue;
            c[a] = c[b] = min(c[a], c[b]);
        }
    return c;
}
int pieces(const vector<int>& c, int skip) {
    int r = 0;
    for (int v = 0; v < (int)c.size(); v++) r += v != skip && c[v] == v;
    return r;
}
vector<vector<int>> lists(int n, const Edges& e) {
    vector<vector<int>> g(n);
    for (auto [a, b] : e) g[a].push_back(b), g[b].push_back(a);
    return g;
}

void tests() {
    mt19937 rng(1);
    for (int it = 0; it < 30000; it++) {
        int n = rng() % 9, m = n ? rng() % (2 * n) : 0;
        Edges e(m);
        for (auto& [a, b] : e) a = rng() % n, b = rng() % n;  // loops and copies too
        auto base = label(n, e, -1, -1);
        int cc = pieces(base, -1);
        Bridges br(n, e);
        vector<vector<int>> without(m);
        int bridges = 0;
        for (int i = 0; i < m; i++) {
            without[i] = label(n, e, i, -1);
            bool want = pieces(without[i], -1) > cc;
            CHECK(want == (bool)br.isBridge[i]);
            bridges += want;
        }
        BridgeTree bt(n, e);
        CHECK((int)bt.tree.size() == cc + bridges);
        for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) {
            bool same = base[a] == base[b];
            int cut = 0;
            for (int i = 0; i < m; i++) if (base[a] == base[b] && without[i][a] != without[i][b]) cut++;
            CHECK((bt.comp[a] == bt.comp[b]) == (same && cut == 0));
            if (same) {  // distance in the tree is the number of separating bridges
                vector<int> d(bt.tree.size(), -1), q = {bt.comp[a]};
                d[q[0]] = 0;
                for (int i = 0; i < (int)q.size(); i++)
                    for (int u : bt.tree[q[i]]) if (d[u] < 0) d[u] = d[q[i]] + 1, q.push_back(u);
                CHECK(d[bt.comp[b]] == cut);
            }
        }
        auto g = lists(n, e);
        CutVertices cv(g);
        BlockCutTree bc(g);
        for (int v = 0; v < n; v++) {
            bool want = pieces(label(n, e, -1, v), v) > cc;
            CHECK(want == (bool)cv.isCut[v]);
            CHECK(want == (bc.tree[v].size() >= 2));
        }
        // blocks by definition: maximal vertex sets, connected and without own cut vertex
        if (it % 10 == 0) {
            set<vector<int>> want, got;
            vector<int> good;
            for (int s = 1; s < 1 << n; s++) {
                vector<int> id(n, -1), vs;
                for (int v = 0; v < n; v++) if (s >> v & 1) id[v] = vs.size(), vs.push_back(v);
                Edges f;
                for (auto [a, b] : e) if (id[a] >= 0 && id[b] >= 0) f.push_back({id[a], id[b]});
                int k = vs.size();
                bool ok = pieces(label(k, f, -1, -1), -1) == 1;
                for (int v = 0; v < k && ok; v++) ok = pieces(label(k, f, -1, v), v) <= 1;
                if (ok) good.push_back(s);
            }
            for (int s : good) {
                bool maximal = true;
                for (int t : good) if (t != s && (t & s) == s) maximal = false;
                if (!maximal) continue;
                vector<int> vs;
                for (int v = 0; v < n; v++) if (s >> v & 1) vs.push_back(v);
                want.insert(vs);
            }
            for (auto b : bc.blocks) sort(b.begin(), b.end()), got.insert(b);
            CHECK(want == got && got.size() == bc.blocks.size());
        }
        // it is a forest with one tree per connected component
        size_t deg = 0;
        for (auto& r : bc.tree) deg += r.size();
        CHECK(deg / 2 + cc == bc.tree.size());
    }
    {
        int n = 200000;
        Edges path, big;
        for (int i = 1; i < n; i++) path.push_back({i - 1, i});
        for (int i = 1; i < n; i++) big.push_back({(int)(rng() % i), i});
        for (int i = 0; i < 300000; i++) big.push_back({(int)(rng() % n), (int)(rng() % n)});
        Bridges b(n, path);
        CHECK(count(b.isBridge.begin(), b.isBridge.end(), 1) == n - 1);
        auto g = lists(n, path);
        BlockCutTree t(g);
        CHECK((int)t.blocks.size() == n - 1);
        CutVertices c(g);
        CHECK(count(c.isCut.begin(), c.isCut.end(), 1) == n - 2);
        BridgeTree bb(n, big);
        auto h = lists(n, big);
        CutVertices ch(h);
        BlockCutTree th(h);
        for (int v = 0; v < n; v++) CHECK((bool)ch.isCut[v] == (th.tree[v].size() >= 2));
    }
}

int main() {  // deep recursion needs more than the default 8 MB stack
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 512u << 20);
    pthread_t th;
    CHECK(!pthread_create(&th, &attr, [](void*) -> void* { tests(); return nullptr; }, nullptr));
    pthread_join(th, nullptr);
}
