#include "two-pointers/pair_sum.hpp"
#include "two-pointers/window.hpp"
#include "two-pointers/distinct.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 9;
        vector<long long> a(n), b(n);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        sort(a.begin(), a.end());
        long long t = (int)(rng() % 41) - 20;
        bool ok = false;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) ok |= a[i] + a[j] == t;
        auto [l, r] = pairWithSum(a, t);
        CHECK(ok == (l != -1));
        if (ok) CHECK(l < r && a[l] + a[r] == t);

        for (auto& x : b) x = rng() % 6;
        long long lim = rng() % 15;
        int best = 0;
        for (int i = 0; i < n; i++) {
            long long s = 0;
            for (int j = i; j < n; j++) if ((s += b[j]) <= lim) best = max(best, j - i + 1);
        }
        CHECK(best == longestWithSumAtMost(b, lim));

        vector<int> c(n);
        for (auto& x : c) x = rng() % max(n, 1);
        int k = rng() % 5;
        long long most = 0, exact = 0;
        for (int i = 0; i < n; i++) {
            set<int> s;
            for (int j = i; j < n; j++) {
                s.insert(c[j]);
                most += (int)s.size() <= k;
                exact += (int)s.size() == k;
            }
        }
        CHECK(most == countAtMostDistinct(c, k));
        CHECK(exact == countExactlyDistinct(c, k));
    }
}
