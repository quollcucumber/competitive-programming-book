#include "prefix-function/prefix_function.hpp"
#include "prefix-function/kmp.hpp"
#include "prefix-function/periods.hpp"
#include "prefix-function/automaton.hpp"
#include "prefix-function/growing_text.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int border(const string& s) {
    for (int k = (int)s.size() - 1; k > 0; k--)
        if (s.substr(0, k) == s.substr(s.size() - k)) return k;
    return 0;
}
vector<int> occ(const string& t, const string& p) {
    vector<int> r;
    for (int i = 0; i + p.size() <= t.size(); i++) if (t.substr(i, p.size()) == p) r.push_back(i);
    return r;
}
int main() {
    CHECK(prefixFunction("").empty());
    CHECK((prefixFunction("abacabab") == vector<int>{0, 0, 1, 0, 1, 2, 3, 2}));
    for (int it = 0; it < 20000; it++) {
        int k = 1 + rng() % 3;
        string s = rnd(1 + rng() % 12, k), p = rnd(1 + rng() % 4, k), t = rnd(rng() % 14, k);
        if (it % 3 == 0) { string u = rnd(1 + rng() % 4, k); s = ""; for (int j = 1 + rng() % 4; j; j--) s += u; }
        int n = s.size(), m = p.size();
        auto pi = prefixFunction(s);
        for (int i = 0; i < n; i++) CHECK(pi[i] == border(s.substr(0, i + 1)));
        CHECK(kmpFind(t, p) == occ(t, p));
        vector<int> per;
        for (int q = 1; q <= n; q++) {
            bool ok = true;
            for (int i = 0; i + q < n; i++) ok &= s[i] == s[i + q];
            if (ok) per.push_back(q);
        }
        CHECK(allPeriods(s) == per);
        for (int a : per) for (int b : per)           // the Fine-Wilf claim in the text
            if (a + b <= n) CHECK(count(per.begin(), per.end(), __gcd(a, b)));
        int block = n;
        for (int q = n; q >= 1; q--) if (n % q == 0) {
            string r;
            while ((int)r.size() < n) r += s.substr(0, q);
            if (r == s) block = q;
        }
        CHECK(repeatingBlock(s) == block);
        auto cnt = prefixOccurrences(s);
        for (int q = 1; q <= n; q++) CHECK(cnt[q] == (long long)occ(s, s.substr(0, q)).size());
        auto go = buildAutomaton(p);
        int st = 0;
        for (size_t i = 0; i < t.size(); i++) {
            st = go[st][t[i] - 'a'];
            int best = 0;
            for (int q = 1; q <= m && q <= (int)i + 1; q++)
                if (t.substr(i + 1 - q, q) == p.substr(0, q)) best = q;
            CHECK(st == best);
        }
    }
    vector<pair<char, char>> starts = {{'a', 'b'}, {'b', 'a'}, {'a', 'a'}, {'b', 'c'}};
    for (auto [x, y] : starts) {
        vector<string> T = {string(1, x), string(1, y)};
        while (T.size() < 13) T.push_back(T[T.size() - 1] + T[T.size() - 2]);
        for (int it = 0; it < 500; it++) {
            string p = rnd(1 + rng() % 5, 3);
            int i = rng() % 13;
            if (rng() % 2) { int a = rng() % T[i].size(); p = T[i].substr(a, 1 + rng() % 7); }
            CHECK(countInFibonacciWord(x, y, p, i) == (long long)occ(T[i], p).size());
        }
    }
    CHECK(countInFibonacciWord('a', 'b', "bab", 6) == 4);
    double t0 = now();
    int N = 1000000;
    string a(N, 'a'), ab = a;
    ab.back() = 'b';
    CHECK(prefixFunction(a)[N - 1] == N - 1 && prefixFunction(ab)[N - 1] == 0);
    CHECK(kmpFind(a, string(N / 2, 'a')).size() == size_t(N / 2 + 1));
    CHECK(kmpFind(a, string(1000, 'a') + "b").empty());
    CHECK(buildAutomaton(a)[N][0] == N);
    countInFibonacciWord('a', 'b', string(1000, 'a'), 1000);
    CHECK(now() - t0 < 4);
}
