#include "scc/kosaraju.hpp"
#include "scc/tarjan.hpp"
#include "scc/condensation.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

void tests() {
    mt19937 rng(1);
    for (int it = 0; it < 40000; it++) {
        int n = rng() % 9, m = n ? rng() % (3 * n) : 0;
        vector<vector<int>> g(n);
        vector<vector<char>> r(n, vector<char>(n, 0));
        for (int i = 0; i < n; i++) r[i][i] = 1;
        while (m--) {
            int a = rng() % n, b = rng() % n;
            g[a].push_back(b);
            r[a][b] = 1;
        }
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (r[i][k] && r[k][j]) r[i][j] = 1;
        Kosaraju K(g);
        SCC T(g);
        CHECK(K.count == T.count);
        set<int> used;
        for (int a = 0; a < n; a++) {
            used.insert(T.comp[a]);
            CHECK(0 <= T.comp[a] && T.comp[a] < T.count);
            for (int b = 0; b < n; b++) {
                bool same = r[a][b] && r[b][a];
                CHECK(same == (K.comp[a] == K.comp[b]));
                CHECK(same == (T.comp[a] == T.comp[b]));
                if (r[a][b]) CHECK(K.comp[a] <= K.comp[b] && T.comp[a] <= T.comp[b]);
            }
        }
        CHECK((int)used.size() == T.count);
        auto dag = condensation(g, T);
        set<pair<int, int>> want, got;
        for (int a = 0; a < n; a++) for (int b : g[a])
            if (T.comp[a] != T.comp[b]) want.insert({T.comp[a], T.comp[b]});
        size_t total = 0;
        for (int c = 0; c < T.count; c++) for (int d : dag[c]) got.insert({c, d}), total++;
        CHECK(want == got && total == got.size());
        vector<int> val(n);
        for (int& x : val) x = (int)(rng() % 21) - 10;
        auto best = smallestReachable(g, val);
        for (int a = 0; a < n; a++) {
            int w = INT_MAX;
            for (int b = 0; b < n; b++) if (r[a][b]) w = min(w, val[b]);
            CHECK(w == best[a]);
        }
    }
    int n = 200000;
    for (int kind = 0; kind < 3; kind++) {  // long path, long cycle, random
        vector<vector<int>> g(n);
        if (kind < 2) for (int i = 0; i + 1 < n; i++) g[i].push_back(i + 1);
        if (kind == 1) g[n - 1].push_back(0);
        if (kind == 2) for (int i = 0; i < 500000; i++) g[rng() % n].push_back(rng() % n);
        Kosaraju K(g);
        SCC T(g);
        CHECK(K.count == T.count);
        if (kind == 0) CHECK(T.count == n);
        if (kind == 1) CHECK(T.count == 1);
        CHECK((int)smallestReachable(g, vector<int>(n, 7)).size() == n);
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
