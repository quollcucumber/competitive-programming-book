#include "gaussian-elimination/mod_solve.hpp"
#include "gaussian-elimination/determinant.hpp"
#include "gaussian-elimination/any_modulus.hpp"
#include "gaussian-elimination/real_solve.hpp"
#include "gaussian-elimination/gf2_solve.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// The sum over all permutations.
__int128 bruteDet(const vector<vector<long long>>& A) {
    int n = A.size();
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    __int128 sum = 0;
    do {
        int inversions = 0;
        __int128 prod = 1;
        for (int i = 0; i < n; i++) {
            prod *= A[i][p[i]];
            for (int j = 0; j < i; j++) inversions += p[j] > p[i];
        }
        sum += inversions % 2 ? -prod : prod;
    } while (next_permutation(p.begin(), p.end()));
    return sum;
}

Row timesVector(const Matrix& A, const Row& x) {
    Row b(A.size(), 0);
    for (size_t i = 0; i < A.size(); i++)
        for (size_t j = 0; j < x.size(); j++) b[i] = (b[i] + A[i][j] * x[j]) % MOD;
    return b;
}

int main() {
    mt19937_64 rng(5);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 6;
        vector<vector<long long>> S(n, vector<long long>(n));
        for (auto& r : S) for (auto& x : r) x = (long long)(rng() % 7) - 3;
        if (n >= 2 && it % 4 == 0) S[n - 1] = S[0];
        __int128 want = bruteDet(S);
        Matrix A = S;
        for (auto& r : A) for (auto& x : r) x = (x + MOD) % MOD;
        CHECK(determinant(A) == (long long)((want % MOD + MOD) % MOD));
        long long m = 1 + rng() % 40;
        auto M = S;
        for (auto& r : M) for (auto& x : r) x = (x % m + m) % m;
        CHECK(determinantAnyMod(M, m) == (long long)((want % m + m) % m));
        Matrix inv = inverseMatrix(A);
        if (n > 0) CHECK(inv.empty() == (want == 0));
        for (size_t c = 0; c < inv.size(); c++) {
            Row col(n), unit(n, 0);
            for (int i = 0; i < n; i++) col[i] = inv[i][c];
            unit[c] = 1;
            CHECK(timesVector(A, col) == unit);
        }
        if (n > 0) {
            vector<vector<double>> R(n, vector<double>(n));
            vector<double> x(n), b(n, 0);
            for (auto& v : x) v = (int)(rng() % 11) - 5;
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) R[i][j] = S[i][j], b[i] += S[i][j] * x[j];
            auto got = solveReal(R, b);
            CHECK(got.empty() == (want == 0));
            for (size_t i = 0; i < got.size(); i++) CHECK(fabs(got[i] - x[i]) < 1e-7);
        }
    }
    // Systems: solution, kernel and rank against listing every x over a tiny set. The rank
    // is checked by the size of the largest non-zero minor.
    for (int it = 0; it < 4000; it++) {
        int rows = 1 + rng() % 4, n = 1 + rng() % 4;
        Matrix A(rows, Row(n));
        for (auto& r : A) for (auto& x : r) x = rng() % 3;
        Row b(rows);
        for (auto& x : b) x = rng() % 3;
        auto rankOf = [](const Matrix& M) {
            int R = M.size(), C = M[0].size(), best = 0;
            for (int s = 1; s < (1 << R); s++) for (int t = 1; t < (1 << C); t++) {
                if (__builtin_popcount(s) != __builtin_popcount(t)) continue;
                vector<vector<long long>> sub;
                for (int i = 0; i < R; i++) if (s >> i & 1) {
                    sub.emplace_back();
                    for (int j = 0; j < C; j++) if (t >> j & 1) sub.back().push_back(M[i][j]);
                }
                if (bruteDet(sub) != 0) best = max(best, __builtin_popcount(s));
            }
            return best;
        };
        Matrix withB = A, copy = A;
        for (int i = 0; i < rows; i++) withB[i].push_back(b[i]);
        int r = rankOf(A);
        CHECK((int)reduceRows(copy, n).size() == r);
        Solution s = solveMod(A, b, n);
        CHECK(s.exists == (rankOf(withB) == r));
        if (!s.exists) continue;
        CHECK(timesVector(A, s.x) == b && (int)s.kernel.size() == n - r);
        for (auto& v : s.kernel) CHECK(timesVector(A, v) == Row(rows, 0));
        if (!s.kernel.empty()) {
            Matrix K = s.kernel;
            CHECK(reduceRows(K, n).size() == s.kernel.size());
        }
    }
    CHECK(solveMod({}, {}, 2).kernel.size() == 2);
    for (int it = 0; it < 6000; it++) {
        int rows = rng() % 6, n = 1 + rng() % 6;
        vector<int> eq(rows), rhs(rows);
        vector<bitset<MAXV>> row(rows);
        for (int i = 0; i < rows; i++) {
            eq[i] = rng() % (1 << n), rhs[i] = rng() % 2;
            for (int j = 0; j < n; j++) row[i][j] = eq[i] >> j & 1;
            row[i][n] = rhs[i];
        }
        int solutions = 0;
        for (int x = 0; x < (1 << n); x++) {
            bool ok = true;
            for (int i = 0; i < rows; i++) ok &= __builtin_popcount(x & eq[i]) % 2 == rhs[i];
            solutions += ok;
        }
        bitset<MAXV> x;
        int r = solveGF2(row, n, x);
        if (r == -1) { CHECK(solutions == 0); continue; }
        CHECK(solutions == 1 << (n - r));
        for (int i = 0; i < rows; i++)
            CHECK(__builtin_popcount((int)x.to_ulong() & eq[i]) % 2 == rhs[i]);
    }
    {
        int n = 500;
        Matrix A(n, Row(n));
        for (auto& r : A) for (auto& x : r) x = rng() % MOD;
        long long d = determinant(A);
        Matrix inv = inverseMatrix(A);
        CHECK(determinant(inv) * d % MOD == 1);
        CHECK(determinantAnyMod(A, MOD) == d);
        vector<vector<double>> R(n, vector<double>(n));
        vector<double> b(n, 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            R[i][j] = rng() % 1000, b[i] += R[i][j] * j;
        auto x = solveReal(R, b);
        for (int i = 0; i < n; i++) CHECK(fabs(x[i] - i) < 1e-6);
        // tiny pivot: elimination without row swaps would be badly wrong here
        auto y = solveReal({{1e-20, 1}, {1, 1}}, {1, 2}, 1e-9);
        CHECK(fabs(y[0] - 1) < 1e-9 && fabs(y[1] - 1) < 1e-9);
        int m = 2000;
        vector<bitset<MAXV>> row(m), orig;
        for (auto& r : row) for (int j = 0; j < m; j++) r[j] = rng() & 1;
        orig = row;
        bitset<MAXV> z;
        CHECK(solveGF2(row, m, z) >= m - 40);
        CHECK(z.none());
    }
}
