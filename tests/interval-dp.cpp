#include "interval-dp/merge_piles.hpp"
#include "interval-dp/merge_circle.hpp"
#include "interval-dp/matrix_chain.hpp"
#include "interval-dp/bracket_subsequence.hpp"
#include "interval-dp/palindromes.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

long long bruteMerge(vector<long long> a, bool circle) {
    int n = a.size();
    if (n == 1) return 0;
    long long best = LLONG_MAX;
    for (int i = 0; i < (circle ? n : n - 1); i++) {
        auto b = a; int j = (i + 1) % n;
        b[i] += b[j]; b.erase(b.begin() + j);
        best = min(best, a[i] + a[j] + bruteMerge(b, circle));
    }
    return best;
}
long long bruteChain(vector<int> d) {
    if (d.size() <= 2) return 0;
    long long best = LLONG_MAX;
    for (size_t i = 1; i + 1 < d.size(); i++) {
        auto e = d; e.erase(e.begin() + i);
        best = min(best, (long long)d[i - 1] * d[i] * d[i + 1] + bruteChain(e));
    }
    return best;
}
// Evaluates a bracket string; returns (rows, columns, cost).
array<long long, 3> evalChain(const string& s, size_t& p, const vector<int>& d) {
    if (s[p] != '(') { int v = 0; while (p < s.size() && isdigit(s[p])) v = v * 10 + s[p++] - '0'; return {d[v], d[v + 1], 0}; }
    p++; auto x = evalChain(s, p, d); CHECK(s[p] == ' '); p++;
    auto y = evalChain(s, p, d); CHECK(s[p] == ')'); p++;
    CHECK(x[1] == y[0]);
    return {x[0], y[1], x[2] + y[2] + x[0] * x[1] * y[1]};
}
bool pal(const string& s) { return s == string(s.rbegin(), s.rend()); }
bool nested(const string& s) {
    string st;
    for (char c : s) if (strchr("([{", c)) st += c; else { if (st.empty()) return false; char o = st.back(); st.pop_back(); if (!((o == '(' && c == ')') || (o == '[' && c == ']') || (o == '{' && c == '}'))) return false; }
    return st.empty();
}
int main() {
    mt19937 rng(5);
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 7 + 1;
        vector<long long> a(n);
        for (auto& x : a) x = rng() % (it % 3 ? 12 : 3);
        CHECK(mergeRow(a) == bruteMerge(a, false));
        CHECK(mergeCircle(a) == bruteMerge(a, true));
        vector<int> d(n + 1);
        for (int& x : d) x = rng() % 9 + 1;
        MatrixChain mc(d);
        CHECK(mc.cost[0][n] == bruteChain(d));
        size_t p = 0; string b = mc.brackets(0, n);
        CHECK(evalChain(b, p, d)[2] == mc.cost[0][n] && p == b.size());
    }
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 11; string s, t;
        for (int i = 0; i < n; i++) s += "()[]{}"[rng() % (it % 2 ? 4 : 6)], t += 'a' + rng() % (it % 3 + 1);
        int bn = 0, bp = 0;
        for (int m = 0; m < 1 << n; m++) {
            string u, v;
            for (int i = 0; i < n; i++) if (m >> i & 1) u += s[i], v += t[i];
            if (nested(u)) bn = max(bn, (int)u.size());
            if (pal(v)) bp = max(bp, (int)v.size());
        }
        CHECK(longestNested(s) == bn);
        string q = longestPalSubsequence(t);
        size_t k = 0; for (char c : t) if (k < q.size() && q[k] == c) k++;
        CHECK((int)q.size() == bp && pal(q) && k == q.size());
        int cuts = n ? n : 0;
        for (int m = 0; n && m < 1 << (n - 1); m++) {
            bool ok = true; string cur;
            for (int i = 0; i < n; i++) { cur += t[i]; if (i == n - 1 || m >> i & 1) { ok &= pal(cur); cur = ""; } }
            if (ok) cuts = min(cuts, __builtin_popcount(m) + 1);
        }
        CHECK(fewestPalPieces(t) == cuts);
    }
    // near contest limits
    vector<long long> a(500); for (auto& x : a) x = rng() % 1000000000;
    CHECK(mergeRow(a) >= mergeCircle(a));
    vector<int> d(501); for (int& x : d) x = rng() % 1000 + 1;
    CHECK(MatrixChain(d).cost[0][500] > 0);
    string s(5000, 'a'); CHECK(longestPalSubsequence(s) == s && fewestPalPieces(s) == 1);
    CHECK(longestNested(string(250, '(') + string(250, ')')) == 500);
    // the numbers printed in the chapter
    CHECK(mergeRow({4, 3, 3, 4}) == 28);
    CHECK(MatrixChain({10, 30, 5, 60}).cost[0][3] == 4500);
    CHECK(mergeRow({1, 5, 5, 1}) == 24 && mergeCircle({1, 5, 5, 1}) == 21);
    CHECK(longestNested("([)]") == 2);
    CHECK(longestPalSubsequence("CHARACTER").size() == 5 && fewestPalPieces("CHARACTER") == 7);
}
