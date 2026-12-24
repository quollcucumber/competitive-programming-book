#include "combinatorial-games/acyclic.hpp"
#include "combinatorial-games/nim.hpp"
#include "combinatorial-games/misere_nim.hpp"
#include "combinatorial-games/retrograde.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

map<vector<long long>, bool> memo[2];
bool nimWins(vector<long long> p, bool misere) {
    sort(p.begin(), p.end());
    auto it = memo[misere].find(p);
    if (it != memo[misere].end()) return it->second;
    bool any = false, win = false;
    for (size_t i = 0; i < p.size(); i++)
        for (long long s = 0; s < p[i]; s++) {
            any = true;
            auto q = p;
            q[i] = s;
            if (!nimWins(q, misere)) win = true;
        }
    if (!any) win = misere;
    return memo[misere][p] = win;
}

int main() {
    mt19937 rng(1);
    CHECK(solveAcyclicGame({}).empty());
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 9 + 1;
        vector<int> name(n);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin(), name.end(), rng);
        vector<vector<int>> dag(n);
        vector<int> brute(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) if (rng() % 3 == 0) {
                dag[name[i]].push_back(name[j]);
                if (!brute[j]) brute[i] = 1;
            }
        }
        auto w = solveAcyclicGame(dag);
        for (int i = 0; i < n; i++) CHECK(w[name[i]] == brute[i]);
        auto r = solveCyclicGame(dag);
        for (int i = 0; i < n; i++) CHECK(r.outcome[name[i]] == (brute[i] ? WIN : LOSE));
    }
    for (int it = 0; it < 5000; it++) {
        int k = rng() % 5;
        vector<long long> p(k);
        for (auto& x : p) x = rng() % 7;
        for (int mis = 0; mis < 2; mis++) {
            auto [i, s] = mis ? misereNimMove(p) : nimMove(p);
            bool win = nimWins(p, mis), empty = accumulate(p.begin(), p.end(), 0LL) == 0;
            if (empty) { CHECK(i == -1); continue; }
            CHECK(win == (i != -1));
            if (win) {
                CHECK(0 <= s && s < p[i]);
                auto q = p;
                q[i] = s;
                CHECK(!nimWins(q, mis));
            }
        }
    }
    CHECK((nimMove({(1LL << 62) | 5, 1LL << 62}) == pair<int, long long>{0, 1LL << 62}));
    for (int it = 0; it < 20000; it++) {  // brute force: best result within k moves
        int n = rng() % 8 + 1, dens = rng() % 4 + 2;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if ((int)(rng() % 9) < dens / 2 + 1) {
            g[i].push_back(j);
            if (rng() % 9 == 0) g[i].push_back(j);
        }
        vector<int> state(n), len(n, -1);
        for (int k = 0; k <= 2 * n + 2; k++) {
            auto ns = state;
            for (int v = 0; v < n; v++) if (!state[v]) {
                bool all = true, some = false;
                for (int u : g[v]) { all &= state[u] == 1; some |= state[u] == 2; }
                if (some) ns[v] = 1, len[v] = k;
                else if (all) ns[v] = 2, len[v] = k;
            }
            state = ns;
        }
        auto r = solveCyclicGame(g);
        for (int v = 0; v < n; v++) {
            CHECK((int)r.outcome[v] == state[v]);
            CHECK(r.length[v] == len[v]);
        }
    }
    int n = 300000;
    vector<vector<int>> big(n);
    for (int i = 0; i < n; i++) for (int j = 0; j < 4; j++) big[i].push_back(rng() % n);
    for (int i = 0; i < 1000; i++) big[i].clear();
    auto r = solveCyclicGame(big);
    CHECK(count(r.outcome.begin(), r.outcome.end(), WIN) > 0);
}
