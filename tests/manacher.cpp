#include "manacher/manacher.hpp"
#include "manacher/uses.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    CHECK(countPalindromes("") == 0 && longestPalindrome("") == make_pair(0, 0));
    CHECK((Palindromes("abacabacab").odd == vector<int>{1, 2, 1, 4, 1, 5, 1, 3, 1, 1}));
    CHECK((Palindromes("abbaabb").even == vector<int>{0, 0, 2, 0, 3, 0, 1}));
    for (int it = 0; it < 30000; it++) {
        string s = rnd(rng() % 14, 1 + rng() % 3);
        int n = s.size();
        Palindromes p(s);
        vector<int> odd(n, 0), even(n, 0), len(n, 0);
        long long cnt = 0;
        pair<int, int> best = {0, 0};
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) {
            string t = s.substr(l, r - l + 1), u(t.rbegin(), t.rend());
            CHECK(p.isPalindrome(l, r) == (t == u));
            if (t != u) continue;
            cnt++;
            int L = r - l + 1;
            (L % 2 ? odd : even)[l + L / 2]++;
            len[r] = max(len[r], L);
            if (L > best.second) best = {l, L};
        }
        CHECK(p.odd == odd && p.even == even);
        CHECK(countPalindromes(s) == cnt && longestPalindrome(s) == best);
        CHECK(longestEndingAt(s) == len);
    }
    double t0 = now();
    long long N = 2000000;
    string a(N, 'a');
    CHECK(countPalindromes(a) == N * (N + 1) / 2);
    CHECK(longestPalindrome(a) == make_pair(0, (int)N));
    CHECK(longestEndingAt(a)[N - 1] == N);
    CHECK(now() - t0 < 2);
}
