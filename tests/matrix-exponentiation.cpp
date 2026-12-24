#include "matrix-exponentiation/matrix.hpp"
#include "matrix-exponentiation/recurrence.hpp"
#include "matrix-exponentiation/many_queries.hpp"
#include "matrix-exponentiation/min_plus.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937_64 rng(4);
    for (int it = 0; it < 2000; it++) {
        int n = 1 + rng() % 4, e = rng() % 20;
        Matrix A(n, vector<long long>(n));
        for (auto& r : A) for (auto& x : r) x = it % 2 ? rng() % MOD : rng() % 3;
        Matrix slow(n, vector<long long>(n, 0));
        for (int i = 0; i < n; i++) slow[i][i] = 1;
        for (int i = 0; i < e; i++) slow = multiply(slow, A);
        CHECK(matrixPower(A, e) == slow);
        vector<long long> v(n);
        for (auto& x : v) x = rng() % MOD;
        Matrix column(n, vector<long long>(1));
        for (int i = 0; i < n; i++) column[i][0] = v[i];
        MatrixPowers powers(A, 5);
        auto fast = powers.apply(e, v);
        auto want = multiply(slow, column);
        for (int i = 0; i < n; i++) CHECK(fast[i] == want[i][0]);
    }
    for (int it = 0; it < 3000; it++) {  // number of walks by listing them
        int n = 1 + rng() % 3, len = rng() % 6;
        Matrix A(n, vector<long long>(n));
        for (auto& r : A) for (auto& x : r) x = rng() % 3;
        Matrix P = matrixPower(A, len);
        for (int s = 0; s < n; s++) {
            vector<long long> cnt(n, 0);
            function<void(int, int, long long)> go = [&](int v, int left, long long copies) {
                if (left == 0) { cnt[v] += copies; return; }
                for (int to = 0; to < n; to++) if (A[v][to]) go(to, left - 1, copies * A[v][to]);
            };
            go(s, len, 1);
            for (int t = 0; t < n; t++) CHECK(P[s][t] == cnt[t] % MOD);
        }
    }
    for (int it = 0; it < 3000; it++) {
        int k = 1 + rng() % 5;
        vector<long long> c(k), f(k);
        for (auto& x : c) x = rng() % MOD;
        for (auto& x : f) x = rng() % MOD;
        long long add = rng() % MOD;
        vector<long long> all = f;
        for (int i = k; i < 40; i++) {
            long long v = add;
            for (int j = 0; j < k; j++) v = (v + c[j] * all[i - 1 - j]) % MOD;
            all.push_back(v);
        }
        int n = rng() % 40;
        CHECK(recurrenceTerm(c, add, f, n) == all[n]);
    }
    CHECK(recurrenceTerm({1}, 1, {0}, 1000000000000000000LL) == 1000000000000000000LL % MOD);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 5, k = rng() % 9;
        Dist W(n, vector<long long>(n));
        for (auto& r : W) for (auto& x : r) x = rng() % 3 ? (long long)(rng() % 21) - 10 : INF;
        Dist slow(n, vector<long long>(n, INF));
        for (int i = 0; i < n; i++) slow[i][i] = 0;
        for (int step = 0; step < k; step++) {
            Dist next(n, vector<long long>(n, INF));
            for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int t = 0; t < n; t++)
                if (slow[i][j] != INF && W[j][t] != INF)
                    next[i][t] = min(next[i][t], slow[i][j] + W[j][t]);
            slow = next;
        }
        CHECK(exactlyKEdges(W, k) == slow);
    }
    {
        int n = 100;
        Matrix A(n, vector<long long>(n));
        for (auto& r : A) for (auto& x : r) x = rng() % MOD;
        Matrix P = matrixPower(A, 1000000000000000000LL);
        CHECK(multiply(P, A) == multiply(A, P));
        Dist W(n, vector<long long>(n, 1));
        CHECK(exactlyKEdges(W, 1000000000)[3][7] == 1000000000);
        MatrixPowers powers(A, 60);
        vector<long long> v(n, 1);
        for (int q = 0; q < 200; q++) v = powers.apply(rng() >> 4, v);
        vector<long long> unit(n, 0);
        unit[5] = 1;
        auto col = powers.apply(1000000000000000000LL, unit);
        for (int i = 0; i < n; i++) CHECK(col[i] == P[i][5]);
    }
}
