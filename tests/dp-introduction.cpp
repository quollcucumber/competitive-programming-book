#include "dp-introduction/coins_memo.hpp"
#include "dp-introduction/coins_table.hpp"
#include "dp-introduction/coin_ways.hpp"
#include "dp-introduction/grid_path.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// All multisets (from == index) or all sequences of coins, by plain recursion.
void enumerate(const vector<int>& c, int left, int from, bool ordered, int used, int& best, int& ways) {
    if (left == 0) { ways++; best = min(best, used); return; }
    for (int i = ordered ? 0 : from; i < (int)c.size(); i++)
        if (c[i] <= left) enumerate(c, left - c[i], i, ordered, used + 1, best, ways);
}
long long bruteGrid(const vector<vector<int>>& a, int i, int j) {
    int R = a.size(), C = a[0].size();
    if (i == R - 1 && j == C - 1) return a[i][j];
    long long b = LLONG_MIN;
    if (i + 1 < R) b = max(b, bruteGrid(a, i + 1, j));
    if (j + 1 < C) b = max(b, bruteGrid(a, i, j + 1));
    return b + a[i][j];
}
int main() {
    mt19937 rng(1);
    const int P = 1000000007;
    for (int it = 0; it < 5000; it++) {
        set<int> st;
        int k = rng() % 5;
        while ((int)st.size() < k) st.insert(rng() % 9 + 1);
        vector<int> c(st.begin(), st.end());
        shuffle(c.begin(), c.end(), rng);
        int s = rng() % 15;
        int best = 1e9, w1 = 0, w2 = 0, dummy = 1e9;
        enumerate(c, s, 0, true, 0, best, w1);
        enumerate(c, s, 0, false, 0, dummy, w2);
        CHECK(best == dummy);
        CoinMemo m(c, s);
        CHECK(m.f(s) == best);
        auto [used, ok] = fewestCoins(c, s);
        CHECK(ok == (best < 1e9));
        if (ok) {
            CHECK((int)used.size() == best && accumulate(used.begin(), used.end(), 0) == s);
            for (int x : used) CHECK(st.count(x));
        }
        CHECK(orderedWays(c, s, P) == w1 && unorderedWays(c, s, P) == w2);
        CHECK(orderedWays(c, s, 7) == w1 % 7 && unorderedWays(c, s, 7) == w2 % 7);
    }
    for (int it = 0; it < 5000; it++) {
        int R = rng() % 6 + 1, C = rng() % 6 + 1;
        vector<vector<int>> a(R, vector<int>(C));
        for (auto& r : a) for (int& x : r) x = (int)(rng() % 21) - (it % 2 ? 10 : 20);
        long long b = bruteGrid(a, 0, 0);
        CHECK(bestGridPath(a) == b);
        auto [v, mv] = bestGridMoves(a);
        CHECK(v == b && (int)mv.size() == R + C - 2);
        int i = 0, j = 0; long long t = a[0][0];
        for (char ch : mv) { (ch == 'D' ? i : j)++; CHECK(i < R && j < C); t += a[i][j]; }
        CHECK(t == b);
    }
    // the numbers printed in the chapter
    CHECK(fewestCoins({1, 4, 5}, 13).first.size() == 3 && fewestCoins({1, 4, 5}, 8).first.size() == 2);
    CHECK(orderedWays({1, 2, 3}, 4, P) == 7 && unorderedWays({1, 2, 3}, 4, P) == 4);
    // near contest limits
    vector<int> c;
    for (int i = 0; i < 100; i++) c.push_back(i + 1);
    CHECK(fewestCoins(c, 1000000).first.size() == 10000);
    orderedWays(c, 1000000, P); unorderedWays(c, 1000000, P);
    CoinMemo big({5, 7, 11}, 100000);
    CHECK(big.f(100000) == (int)fewestCoins({5, 7, 11}, 100000).first.size());
    vector<vector<int>> g(3000, vector<int>(3000, 1000000000));
    CHECK(bestGridPath(g) == 5999000000000LL && bestGridMoves(g).first == 5999000000000LL);
}
