#include "dp-automata-matrix/automaton.hpp"
#include "dp-automata-matrix/avoid_pattern.hpp"
#include "dp-automata-matrix/long_words.hpp"
#include "dp-automata-matrix/spaced_sum.hpp"
#include "dp-automata-matrix/explore.hpp"
#include "dp-automata-matrix/inner_tables.hpp"
#include "dp-automata-matrix/merge_states.hpp"
#include "dp-automata-matrix/lcs_counts.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
const long long P = 1000000007;

template <class F> void allWords(int n, int k, F f) {
    vector<int> w(n, 0);
    while (true) {
        f(w);
        int i = 0;
        while (i < n && w[i] == k - 1) w[i++] = 0;
        if (i == n) return;
        w[i]++;
    }
}
int run(const Automaton& a, const vector<int>& w) {
    int s = 0;
    for (int c : w) s = a.next[s][c];
    return a.accept[s];
}
int main() {
    mt19937 rng(9);
    for (int it = 0; it < 700; it++) {
        int k = 1 + rng() % 3, n = rng() % 7;
        vector<int> p(1 + rng() % 5), value(k), t(rng() % 6);
        for (auto& c : p) c = rng() % k;
        for (auto& c : t) c = rng() % (k + 1);           // may contain a foreign letter
        for (auto& v : value) v = (int)(rng() % 7) - 3;
        int K = rng() % 5, T = rng() % 10;
        auto positive = value;
        for (auto& v : positive) v = abs(v) + 1;
        Automaton A = avoidPattern(p, k), B = blocksAtMost(value, K), C = canReach(positive, T);
        Automaton A2 = mergeStates(A), B2 = mergeStates(B), C2 = mergeStates(C);
        CHECK(C2.next.size() <= C.next.size());
        long long a = 0, b = 0, c = 0;
        vector<long long> byLcs(t.size() + 1, 0);
        allWords(n, k, [&](const vector<int>& w) {
            bool has = search(w.begin(), w.end(), p.begin(), p.end()) != w.end();
            int worst = 0;
            for (int i = 0; i < n; i++) for (int j = i, s = 0; j < n; j++) s += value[w[j]], worst = max(worst, s);
            bool reach = false;
            for (int s = 0; s < 1 << n; s++) {
                int sum = 0;
                for (int i = 0; i < n; i++) if (s >> i & 1) sum += positive[w[i]];
                reach |= sum == T;
            }
            CHECK(run(A, w) == !has && run(A2, w) == !has);
            CHECK(run(B, w) == (worst <= K) && run(B2, w) == (worst <= K));
            CHECK(run(C, w) == reach && run(C2, w) == reach);
            a += !has, b += worst <= K, c += reach;
            int lcs = 0;
            for (int s = 0; s < 1 << t.size(); s++) {
                int at = 0, len = __builtin_popcount(s);
                bool ok = true;
                for (int j = 0; j < (int)t.size(); j++) if (s >> j & 1) {
                    while (at < n && w[at] != t[j]) at++;
                    if (at++ >= n) ok = false;
                }
                if (ok) lcs = max(lcs, len);
            }
            byLcs[lcs]++;
        });
        CHECK(countWords(A, n, P) == a && countLongWords(A, n, P) == a);
        CHECK(countWords(B, n, P) == b && countLongWords(B2, n, P) == b);
        CHECK(countWords(C2, n, P) == c && countLongWords(C, n, P) == c);
        CHECK(countByLcs(t, k, n, P) == byLcs);
        int far = 100 + rng() % 200;
        CHECK(countWords(A, far, P) == countLongWords(A, far, P));
    }
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 9;
        vector<long long> a(n);
        for (auto& x : a) x = (int)(rng() % 15) - 5;
        SpacedSum tree(a);
        for (int q = 0; q < 4; q++) {
            long long best = 0;
            for (int s = 0; s < 1 << n; s++) if (!(s & s >> 1)) {
                long long sum = 0;
                for (int i = 0; i < n; i++) if (s >> i & 1) sum += a[i];
                best = max(best, sum);
            }
            CHECK(tree.best() == best);
            if (n) { int i = rng() % n; a[i] = (int)(rng() % 15) - 5; tree.change(i, a[i]); }
        }
    }
    vector<int> p(100);
    for (auto& c : p) c = rng() % 2;
    Automaton A = avoidPattern(p, 26);
    CHECK(countLongWords(A, 200000, P) == countWords(A, 200000, P));
    countLongWords(A, 1000000000000000000LL, P);
    Automaton C = canReach({1, 2, 3}, 12), D = mergeStates(C);
    cerr << C.next.size() << " tables, merged " << D.next.size() << "\n";
    Automaton E = canReach({1, 2, 3, 4, 5, 6}, 20), F = mergeStates(E);
    cerr << E.next.size() << " tables, merged " << F.next.size() << "\n";
    vector<int> t(15);
    for (auto& c : t) c = rng() % 4;
    auto r = countByLcs(t, 4, 1000, P);
    CHECK(r[15] > 0);
    vector<long long> big(200000);
    for (auto& x : big) x = 1000000000;
    SpacedSum tree(big);
    for (int q = 0; q < 200000; q++) tree.change(rng() % 200000, 1000000000);
    CHECK(tree.best() == 100000LL * 1000000000);
}
