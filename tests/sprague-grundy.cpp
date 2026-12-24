#include "sprague-grundy/grundy_dag.hpp"
#include "sprague-grundy/kayles.hpp"
#include "sprague-grundy/staircase.hpp"
#include "sprague-grundy/nimber.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

map<vector<int>, bool> memoTok;
const vector<vector<int>>* G;
bool tokWins(vector<int> t) {
    sort(t.begin(), t.end());
    auto it = memoTok.find(t);
    if (it != memoTok.end()) return it->second;
    bool win = false;
    for (size_t i = 0; i < t.size(); i++) for (int u : (*G)[t[i]]) {
        auto q = t;
        q[i] = u;
        if (!tokWins(q)) win = true;
    }
    return memoTok[t] = win;
}
map<vector<long long>, bool> memoSt;
bool stairWins(const vector<long long>& c) {
    auto it = memoSt.find(c);
    if (it != memoSt.end()) return it->second;
    bool win = false;
    for (size_t i = 1; i < c.size(); i++) for (int k = 1; k <= c[i]; k++) {
        auto d = c;
        d[i] -= k;
        d[i - 1] += k;
        if (!stairWins(d)) win = true;
    }
    return memoSt[c] = win;
}
map<int, bool> memoK;
bool kaylesWins(int mask, int n) {  // whole game on one row, no Grundy numbers
    auto it = memoK.find(mask);
    if (it != memoK.end()) return it->second;
    bool win = false;
    for (int i = 0; i < n && !win; i++) if (mask >> i & 1) {
        if (!kaylesWins(mask ^ (1 << i), n)) win = true;
        if (i + 1 < n && (mask >> (i + 1) & 1) && !kaylesWins(mask ^ (3 << i), n)) win = true;
    }
    return memoK[mask] = win;
}

int main() {
    mt19937 rng(1);
    CHECK(mexOf({}) == 0 && mexOf({0, 1, 5, 2, 1}) == 3 && mexOf({1}) == 0);
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 8 + 1, k = rng() % 4;
        vector<vector<int>> g(n);
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (rng() % 2) g[i].push_back(j);
        auto gr = grundyNumbers(g);
        for (int i = 0; i < n; i++) {
            set<int> s;
            for (int j : g[i]) s.insert(gr[j]);
            CHECK(!s.count(gr[i]));
            for (int x = 0; x < gr[i]; x++) CHECK(s.count(x));
        }
        vector<int> t(k);
        for (auto& x : t) x = rng() % n;
        G = &g;
        memoTok.clear();
        auto [i, u] = winningTokenMove(g, gr, t);
        CHECK(tokWins(t) == (i != -1));
        if (i != -1) { auto q = t; q[i] = u; CHECK(!tokWins(q)); }
    }
    auto ka = kaylesGrundy(3000);
    int N = 18;
    for (int it = 0; it < 3000; it++) {
        int mask = rng() % (1 << N), x = 0, run = 0;
        for (int i = 0; i <= N; i++) {
            if (i < N && (mask >> i & 1)) run++;
            else x ^= ka[run], run = 0;
        }
        CHECK(kaylesWins(mask, N) == (x != 0));
    }
    CHECK((provenPeriod(ka, 2) == pair<int, int>{71, 12}));
    CHECK((provenPeriod(vector<int>(ka.begin(), ka.begin() + 100), 2) == pair<int, int>{-1, -1}));
    for (int n = 71; n + 12 <= 3000; n++) CHECK(ka[n] == ka[n + 12]);
    for (int it = 0; it < 3000; it++) {
        vector<long long> c(rng() % 5);
        for (auto& x : c) x = rng() % 4;
        auto [i, k] = staircaseMove(c);
        CHECK(stairWins(c) == (i != -1));
        if (i != -1) {
            CHECK(k >= 1 && k <= c[i]);
            auto d = c;
            d[i] -= k;
            d[i - 1] += k;
            CHECK(!stairWins(d));
        }
    }
    static int P[256][256];
    for (int a = 0; a < 256; a++) for (int b = 0; b < 256; b++) {
        if (max(a, b) >= 64) { P[a][b] = -1; continue; }
        set<int> s;
        for (int x = 0; x < a; x++) for (int y = 0; y < b; y++) s.insert(P[x][b] ^ P[a][y] ^ P[x][y]);
        while (s.count(P[a][b])) P[a][b]++;
        CHECK((int)nimMul(a, b) == P[a][b]);
    }
    mt19937_64 r64(2);
    for (int it = 0; it < 20000; it++) {
        int sh = rng() % 64;
        Nimber a = r64() >> sh, b = r64(), c = r64();
        CHECK(nimMul(a, b) == nimMul(b, a));
        CHECK(nimMul(a, b ^ c) == (nimMul(a, b) ^ nimMul(a, c)));
        CHECK(nimMul(nimMul(a, b), c) == nimMul(a, nimMul(b, c)));
        CHECK(nimMul(a, 1) == a && nimMul(a, 0) == 0);
    }
    Nimber acc = 1;
    for (int i = 0; i < 1000000; i++) acc = nimMul(acc, r64() | 1);
    CHECK(acc != 0);
}
