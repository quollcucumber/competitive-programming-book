#include "z-function/z_function.hpp"
#include "z-function/z_match.hpp"
#include "z-function/z_to_prefix.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    CHECK(zFunction("").empty());
    CHECK((zFunction("aabaacaabaab") == vector<int>{12, 1, 0, 2, 1, 0, 5, 1, 0, 3, 1, 0}));
    CHECK((prefixFromZ(zFunction("aabaacaabaab")) == vector<int>{0, 1, 0, 1, 2, 0, 1, 2, 3, 4, 5, 3}));
    for (int it = 0; it < 30000; it++) {
        int k = 1 + rng() % 3;
        string s = rnd(rng() % 13, k), p = rnd(1 + rng() % 5, k);
        int n = s.size(), m = p.size();
        vector<int> z(n), pi(n, 0);
        for (int i = 0; i < n; i++) while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        CHECK(zFunction(s) == z);
        for (int i = 0; i < n; i++)
            for (int b = 1; b <= i; b++) if (s.substr(0, b) == s.substr(i + 1 - b, b)) pi[i] = b;
        CHECK(prefixFromZ(z) == pi);
        auto lead = matchLengths(s, p);
        vector<int> near;
        for (int i = 0; i < n; i++) {
            int q = 0;
            while (q < m && i + q < n && s[i + q] == p[q]) q++;
            CHECK(lead[i] == q);
            if (i + m <= n) {
                int diff = 0;
                for (int j = 0; j < m; j++) diff += s[i + j] != p[j];
                if (diff <= 1) near.push_back(i);
            }
        }
        CHECK(findWithOneMistake(s, p) == near);
    }
    CHECK((findWithOneMistake("abcabdacc", "abc") == vector<int>{0, 3, 6}));
    double t0 = now();
    int N = 1000000;
    string a(N, 'a');
    auto z = zFunction(a);
    for (int i = 0; i < N; i++) CHECK(z[i] == N - i);
    CHECK(prefixFromZ(z)[N - 1] == N - 1);
    string p(N / 2, 'a');
    p[N / 4] = 'b';
    CHECK(findWithOneMistake(a, p).size() == size_t(N / 2 + 1));
    CHECK(now() - t0 < 2);
}
