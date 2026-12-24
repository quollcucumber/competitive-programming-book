#include "graph-traversal/adjacency.hpp"
#include "graph-traversal/components.hpp"
#include "graph-traversal/bfs.hpp"
#include "graph-traversal/bipartite.hpp"
#include "graph-traversal/grid_bfs.hpp"
#include "graph-traversal/zero_one_bfs.hpp"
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
const int INF = 1e9;

vector<vector<int>> floyd(vector<vector<int>> d) {
    int n = d.size();
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
        d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    return d;
}

void run() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 9, m = n ? rng() % 13 : 0;
        vector<pair<int, int>> e;
        for (int i = 0; i < m; i++) e.push_back({rng() % n, rng() % n});  // loops, repeats
        auto adj = buildAdjacency(n, e);
        vector<vector<int>> mat(n, vector<int>(n, INF)), w01 = mat;
        vector<vector<pair<int, int>>> wadj(n);
        for (int i = 0; i < n; i++) mat[i][i] = w01[i][i] = 0;
        size_t deg = 0;
        for (auto& a : adj) deg += a.size();
        CHECK(deg == 2 * e.size());
        for (auto [u, v] : e) {
            mat[u][v] = min(mat[u][v], 1), mat[v][u] = min(mat[v][u], 1);
            int w = rng() % 2;
            wadj[u].push_back({v, w});
            w01[u][v] = min(w01[u][v], w);
        }
        mat = floyd(mat), w01 = floyd(w01);

        Components c(adj);
        set<int> ids(c.comp.begin(), c.comp.end());
        CHECK((int)ids.size() == c.count && (n == 0 || (*ids.begin() == 0 && *ids.rbegin() == c.count - 1)));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            CHECK((c.comp[i] == c.comp[j]) == (mat[i][j] < INF));

        vector<int> src;
        if (n) for (int k = rng() % 4; k--;) src.push_back(rng() % n);
        auto r = bfs(adj, src);
        for (int v = 0; v < n; v++) {
            int best = INF;
            for (int s : src) best = min(best, mat[s][v]);
            CHECK(r.dist[v] == (best == INF ? -1 : best));
            auto p = pathTo(r, v);
            if (best == INF) { CHECK(p.empty()); continue; }
            CHECK((int)p.size() == best + 1 && p.back() == v && count(src.begin(), src.end(), p[0]));
            for (int i = 0; i + 1 < (int)p.size(); i++) CHECK(mat[p[i]][p[i + 1]] == 1);
        }

        bool possible = false;
        for (int mask = 0; mask < 1 << n && !possible; mask++) {
            bool ok = true;
            for (auto [u, v] : e) ok &= (mask >> u & 1) != (mask >> v & 1);
            possible = ok;
        }
        auto col = twoColour(adj);
        CHECK(col.has_value() == possible);
        if (col) {
            for (int x : *col) CHECK(x == 0 || x == 1);
            for (auto [u, v] : e) CHECK((*col)[u] != (*col)[v]);
        }

        for (int s = 0; s < n; s++) {
            auto d = zeroOneBfs(wadj, s);
            for (int v = 0; v < n; v++) CHECK(d[v] == (w01[s][v] == INF ? INT_MAX : w01[s][v]));
        }

        int R = rng() % 5, C = R ? 1 + rng() % 4 : 0;
        vector<string> g(R, string(C, '.'));
        for (auto& row : g) for (char& ch : row) if (rng() % 3 == 0) ch = '#';
        vector<pair<int, int>> gs;
        for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) if (g[i][j] == '.' && rng() % 5 == 0) gs.push_back({i, j});
        vector<vector<int>> gm(R * C, vector<int>(R * C, INF));
        for (int a = 0; a < R * C; a++) for (int b = 0; b < R * C; b++) {
            if (g[a / C][a % C] == '#' || g[b / C][b % C] == '#') continue;
            int d = abs(a / C - b / C) + abs(a % C - b % C);
            if (d <= 1) gm[a][b] = d;
        }
        gm = floyd(gm);
        auto gd = gridDistances(g, gs);
        CHECK((int)gd.size() == R);
        for (int b = 0; b < R * C; b++) {
            int best = INF;
            for (auto [i, j] : gs) best = min(best, gm[i * C + j][b]);
            CHECK(gd[b / C][b % C] == (best == INF ? -1 : best));
        }
    }
    // The examples in the text.
    vector<vector<int>> want{{0, 1, 2, -1, 2}, {1, -1, 3, -1, 1}, {2, 3, 2, 1, 0}, {-1, 4, 3, 2, 1}};
    CHECK(gridDistances({"...#.", ".#.#.", ".....", "#...."}, {{0, 0}, {2, 4}}) == want);
    vector<vector<pair<int, int>>> z(5);
    for (auto [u, v, w] : vector<array<int, 3>>{{0, 1, 1}, {0, 2, 0}, {1, 2, 0}, {1, 3, 1}, {2, 3, 1}, {3, 4, 0}})
        z[u].push_back({v, w}), z[v].push_back({u, w});
    CHECK((zeroOneBfs(z, 0) == vector<int>{0, 0, 0, 1, 1}));
    vector<vector<int>> jug(24);
    auto id = [](int a, int b) { return a * 6 + b; };
    for (int a = 0; a <= 3; a++) for (int b = 0; b <= 5; b++) {
        int t = min(a, 5 - b), s = min(b, 3 - a);
        for (int x : {id(3, b), id(a, 5), id(0, b), id(a, 0), id(a - t, b + t), id(a + s, b - s)}) jug[id(a, b)].push_back(x);
    }
    auto jr = bfs(jug, {0});
    int best = INF;
    for (int a = 0; a <= 3; a++) if (jr.dist[id(a, 4)] >= 0) best = min(best, jr.dist[id(a, 4)]);
    CHECK(best == 6);
    for (int v : pathTo(jr, id(3, 4))) cout << v / 6 << "," << v % 6 << " ";
    cout << "\n";

    // Large cases, including a long path that forces deep recursion.
    int n = 200000;
    vector<pair<int, int>> e;
    for (int i = 1; i < n; i++) e.push_back({i - 1, i});
    auto adj = buildAdjacency(n, e);
    CHECK(Components(adj).count == 1);
    CHECK(bfs(adj, {0}).dist[n - 1] == n - 1);
    CHECK(twoColour(adj).has_value());
    int M = 1000000;
    vector<vector<pair<int, int>>> big(n);
    for (int i = 0; i < M; i++) e.push_back({rng() % n, rng() % n});
    adj = buildAdjacency(n, e);
    for (auto [u, v] : e) { int w = rng() % 2; big[u].push_back({v, w}), big[v].push_back({u, w}); }
    CHECK(Components(adj).count == 1);
    auto d = zeroOneBfs(big, 0);
    for (int u = 0; u < n; u++) for (auto [v, w] : big[u]) CHECK(d[v] <= d[u] + w);
    vector<string> g(2000, string(2000, '.'));
    CHECK(gridDistances(g, {{0, 0}})[1999][1999] == 3998);
}

int main() { withBigStack(run); }
