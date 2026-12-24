#include "interactive-communication/protocol.hpp"
#include "interactive-communication/adversary.hpp"
#include "interactive-communication/min_max.hpp"
#include "interactive-communication/one_lie.hpp"
#include "interactive-communication/coin_board.hpp"
#include "interactive-communication/permutation_number.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
int lg(long long n) { int k = 0; while ((1LL << k) < n) k++; return k; }
int main() {
    mt19937_64 rng(11);
    for (int n = 1; n <= 130; n++) for (int s = 0; s < n; s++) { int q = 0; CHECK(findSecret(0, n - 1, [&](long long x) { q++; return s >= x; }) == s); CHECK(q <= lg(n)); }
    for (int it = 0; it < 5000; it++) { long long lo = -(long long)(rng() % (1LL << 60)), hi = rng() % (1LL << 60), s = lo + rng() % (hi - lo + 1); int q = 0; CHECK(findSecret(lo, hi, [&](long long x) { q++; return s >= x; }) == s); CHECK(q <= lg(hi - lo + 1)); }
    { // the real protocol, with scripted replies for secret 11 in [1, 16]: questions 9, 13, 11, 12
      istringstream in("1 0 1 0"); ostringstream out; auto a = cin.rdbuf(in.rdbuf()); auto b = cout.rdbuf(out.rdbuf());
      long long r = findSecret(1, 16, askJudge); cin.rdbuf(a); cout.rdbuf(b); CHECK(r == 11 && out.str() == "? 9\n? 13\n? 11\n? 12\n"); }
    // Adversary: smallest number of questions against the best strategy is exactly ceil(log2 n).
    for (int n = 1; n <= 200; n++) { Adversary A{1, n}; long long r = findSecret(1, n, [&](long long x) { return A.ask(x); }); CHECK(A.accept(r) && A.questions == lg(n)); }
    for (int it = 0; it < 20000; it++) { int n = 1 + rng() % 30; Adversary A{1, n}; vector<pair<int,bool>> h;
        while (A.lo < A.hi) { int x = rng() % (n + 3); h.push_back({x, A.ask(x)}); }
        CHECK(A.questions >= lg(n)); int good = 0; for (int s = 1; s <= n; s++) { bool ok = true; for (auto [x, r] : h) ok &= (s >= x) == r; good += ok; if (ok) CHECK(A.accept(s)); else CHECK(!A.accept(s)); } CHECK(good == 1); }
    for (int it = 0; it < 40000; it++) { int n = 1 + rng() % 12, m = 1 + rng() % 12; vector<int> a(n); for (auto& x : a) x = rng() % m; int q = 0;
        auto [i, j] = minAndMax(n, [&](int u, int v) { q++; return a[u] < a[v]; });
        CHECK(a[i] == *min_element(a.begin(), a.end()) && a[j] == *max_element(a.begin(), a.end())); if (n >= 2) CHECK(q <= (3 * n + 1) / 2 - 2); else CHECK(q == 0); }
    for (int s = 0; s < 16; s++) for (int lie = 0; lie <= 7; lie++) { int k = 0; CHECK(findWithOneLie([&](int set) { k++; return __builtin_parity(s & set) ^ (k == lie); }) == s); }
    for (int k = 0; k <= 4; k++) for (int m = 0; m < 1 << (1 << k); m++) { if (k == 4 && rng() % 8) continue; vector<int> c(1 << k); for (int i = 0; i < 1 << k; i++) c[i] = m >> i & 1;
        for (int t = 0; t < 1 << k; t++) { auto d = c; int f = coinToFlip(c, t); CHECK(f >= 0 && f < 1 << k); d[f] ^= 1; CHECK(readMessage(d) == t); } }
    for (int n = 0; n <= 8; n++) { vector<int> p(n); iota(p.begin(), p.end(), 0); unsigned long long id = 0; do { CHECK(permutationToNumber(p) == id); CHECK(numberToPermutation(id, n) == p); id++; } while (next_permutation(p.begin(), p.end())); }
    for (int it = 0; it < 5000; it++) { int n = 20; vector<int> p(n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng); if (it == 0) { sort(p.rbegin(), p.rend()); CHECK(permutationToNumber(p) == 2432902008176639999ULL); } CHECK(numberToPermutation(permutationToNumber(p), n) == p); }
    { int n = 1000000; vector<int> a(n); for (auto& x : a) x = rng() % 1000000007; int q = 0; auto [i, j] = minAndMax(n, [&](int u, int v) { q++; return a[u] < a[v]; }); CHECK(a[i] == *min_element(a.begin(), a.end()) && a[j] == *max_element(a.begin(), a.end()) && q <= 3 * n / 2 - 2);
      vector<int> c(1 << 20); for (auto& x : c) x = rng() % 2; for (int t = 0; t < 20; t++) { int m = rng() % (1 << 20); c[coinToFlip(c, m)] ^= 1; CHECK(readMessage(c) == m); } }
}
