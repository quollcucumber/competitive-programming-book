#include "suffix-array/suffix_array.hpp"
#include "suffix-array/lcp.hpp"
#include "suffix-array/search.hpp"
#include "suffix-array/distinct.hpp"
#include "suffix-array/lcp_query.hpp"
#include "suffix-array/common_substring.hpp"
#include "suffix-array/sais.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

static mt19937 rng(7);
string randomString(int n, int k) {
    string s(n, 'a');
    for (auto& c : s) c = 'a' + rng() % k;
    return s;
}
// Repetitive strings reach the rare branches far more often than uniform ones.
string smallCase(int maxN) {
    int n = rng() % (maxN + 1), k = rng() % 3 + 1, kind = rng() % 4;
    if (kind == 0) {
        string u = randomString(rng() % 4 + 1, k), s;
        while ((int)s.size() < n) s += u;
        s.resize(n);
        if (n && rng() % 2) s[rng() % n] = 'a' + rng() % 3;
        return s;
    }
    if (kind == 1) {
        string a = "a", b = "ab";
        while ((int)b.size() < n) { string c = b + a; a = b; b = c; }
        int from = rng() % (b.size() - n + 1);
        return b.substr(from, n);
    }
    return randomString(n, k);
}

vector<int> bruteSa(const string& s) {
    vector<int> sa(s.size());
    iota(sa.begin(), sa.end(), 0);
    sort(sa.begin(), sa.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
    return sa;
}
int bruteLcp(const string& s, int a, int b) {
    int h = 0;
    while (max(a, b) + h < (int)s.size() && s[a + h] == s[b + h]) h++;
    return h;
}
int sgn(long long x) { return (x > 0) - (x < 0); }

int main() {
    for (int it = 0; it < 30000; it++) {
        string s = it == 0 ? "" : it == 1 ? "a" : smallCase(16);
        if (it % 10 == 5) for (auto& c : s) c = (char)(rng() % 256);   // any byte value
        int n = s.size();
        // std::string compares as unsigned char, as the code does
        vector<int> sa = suffixArray(s), lcp = lcpArray(s, sa);
        CHECK(sa == bruteSa(s));
        CHECK(suffixArrayLinear(s) == sa);
        CHECK((int)lcp.size() == n);
        for (int k = 0; k < n; k++) CHECK(lcp[k] == (k ? bruteLcp(s, sa[k - 1], sa[k]) : 0));
        set<string> all;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++) all.insert(s.substr(i, l));
        CHECK(countDistinctSubstrings(lcp) == (long long)all.size());
        for (int q = 0; q < 5; q++) {
            string p = q < 2 && n ? s.substr(rng() % n, rng() % 5 + 1) : randomString(rng() % 5, 3);
            auto [lo, hi] = findPattern(s, sa, p);
            CHECK(lo <= hi);
            for (int k = 0; k < n; k++) CHECK((s.compare(sa[k], p.size(), p) == 0) == (lo <= k && k < hi));
        }
        if (n) {
            LcpQuery q(s);
            for (int a = 0; a <= n; a++) for (int b = 0; b <= n; b++) {
                CHECK(q.lcp(a, b) == bruteLcp(s, a, b));
                int la = rng() % (n - a + 1), lb = rng() % (n - b + 1);
                CHECK(sgn(q.compare(a, la, b, lb)) == sgn(s.substr(a, la).compare(s.substr(b, lb))));
            }
        }
        if (it % 10 != 5) {
            string b = smallCase(10), got = longestCommonSubstring(s, b);
            size_t best = 0;
            for (auto& x : all) if (b.find(x) != string::npos) best = max(best, x.size());
            CHECK(got.size() == best && s.find(got) != string::npos && b.find(got) != string::npos);
        }
    }
    for (int kind = 0; kind < 3; kind++) {
        int n = 1000000;
        string s = kind == 0 ? string(n, 'a') : randomString(n, kind == 1 ? 2 : 26);
        if (kind == 0) n = 500000, s.resize(n);
        auto t0 = clock();
        vector<int> a = suffixArray(s);
        auto t1 = clock();
        vector<int> b = suffixArrayLinear(s);
        auto t2 = clock();
        CHECK(a == b);
        lcpArray(s, a);
        cout << "n=" << n << " kind " << kind << " doubling " << double(t1 - t0) / CLOCKS_PER_SEC
             << " sais " << double(t2 - t1) / CLOCKS_PER_SEC << "\n";
        CHECK(double(t1 - t0) / CLOCKS_PER_SEC < 5);
    }
}
