#include "linear-recurrences/berlekamp_massey.hpp"
#include "linear-recurrences/kitamasa.hpp"
#include "linear-recurrences/bostan_mori.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// Is there a rule of order L that fits every term? Elimination on the linear system.
bool ruleOfOrder(const vector<long long>& a, int L) {
    vector<vector<long long>> M;
    for (int i = L; i < (int)a.size(); i++) {
        vector<long long> row;
        for (int j = 1; j <= L; j++) row.push_back(a[i - j]);
        row.push_back(a[i]);
        M.push_back(row);
    }
    int r = 0;
    for (int c = 0; c < L && r < (int)M.size(); c++) {
        int p = r;
        while (p < (int)M.size() && !M[p][c]) p++;
        if (p == (int)M.size()) continue;
        swap(M[p], M[r]);
        long long inv = power(M[r][c], MOD - 2);
        for (int i = r + 1; i < (int)M.size(); i++) {
            long long f = M[i][c] * inv % MOD;
            for (int j = c; j <= L; j++) M[i][j] = (M[i][j] + (MOD - f) * M[r][j]) % MOD;
        }
        r++;
    }
    for (int i = r; i < (int)M.size(); i++) if (M[i][L]) return false;
    return true;
}

int main() {
    mt19937_64 rng(7);
    CHECK(berlekampMassey({}).empty() && berlekampMassey({0, 0, 0}).empty());
    CHECK((berlekampMassey({1, 2, 3, 5, 8, 13}) == vector<long long>{1, 1}));
    for (int it = 0; it < 20000; it++) {  // arbitrary short sequences: valid and shortest
        int n = rng() % 11;
        vector<long long> a(n);
        for (auto& x : a) x = it % 2 ? rng() % 3 : rng() % 2 * (rng() % MOD);
        auto c = berlekampMassey(a);
        for (int i = c.size(); i < n; i++) {
            long long s = 0;
            for (size_t j = 0; j < c.size(); j++) s = (s + c[j] * a[i - 1 - j]) % MOD;
            CHECK(s == a[i]);
        }
        if (!c.empty()) CHECK(!ruleOfOrder(a, (int)c.size() - 1));
    }
    for (int it = 0; it < 6000; it++) {  // real recurrences, continued past the input
        int d = 1 + rng() % 6;
        vector<long long> c(d), a(d);
        for (auto& x : c) x = it % 3 ? rng() % MOD : rng() % 2;
        for (auto& x : a) x = it % 3 ? rng() % MOD : rng() % 2;
        while (a.size() < 70) {
            long long s = 0;
            for (int j = 0; j < d; j++) s = (s + c[j] * a[a.size() - 1 - j]) % MOD;
            a.push_back(s);
        }
        auto found = berlekampMassey({a.begin(), a.begin() + 2 * d});
        CHECK((int)found.size() <= d);
        for (int n = 0; n < 70; n += 1 + rng() % 5) {
            CHECK(kitamasa(c, a, n) == a[n] && bostanMori(c, a, n) == a[n]);
            CHECK(kitamasa(found, a, n) == a[n] && bostanMori(found, a, n) == a[n]);
        }
    }
    for (int it = 0; it < 2000; it++) {  // general fractions by long division
        vector<long long> P(1 + rng() % 5), Q(1 + rng() % 5);
        for (auto& x : P) x = rng() % MOD;
        for (auto& x : Q) x = rng() % MOD;
        Q[0] = 1 + rng() % (MOD - 1);
        vector<long long> s(40);
        for (int i = 0; i < 40; i++) {
            long long v = i < (int)P.size() ? P[i] : 0;
            for (int j = 1; j < (int)Q.size() && j <= i; j++) v = (v + (MOD - Q[j]) * s[i - j]) % MOD;
            s[i] = v * power(Q[0], MOD - 2) % MOD;
            CHECK(coefficientOfFraction(P, Q, i) == s[i]);
        }
    }
    int d = 2000;
    vector<long long> c(d), a(d);
    for (auto& x : c) x = rng() % MOD;
    for (auto& x : a) x = rng() % MOD;
    while ((int)a.size() < 2 * d) {
        long long s = 0;
        for (int j = 0; j < d; j++) s = (s + c[j] * a[a.size() - 1 - j]) % MOD;
        a.push_back(s);
    }
    CHECK(berlekampMassey(a) == c);
    long long far = 1000000000000000000LL;
    c.resize(500);
    CHECK(kitamasa(c, a, far) == bostanMori(c, a, far));
}
