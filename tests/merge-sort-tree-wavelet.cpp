#include "merge-sort-tree-wavelet/merge_sort_tree.hpp"
#include "merge-sort-tree-wavelet/cascading_tree.hpp"
#include "merge-sort-tree-wavelet/wavelet_matrix.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(6);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
int main() {
    for (int it = 0; it < 4000; it++) {
        int n = it % 50 == 0 ? rnd(60, 200) : rnd(0, 12);
        int B = it % 3 == 0 ? 1 : it % 3 == 1 ? 3 : 31;
        int M = (1LL << B) - 1;
        vector<int> a(n), neg(n);
        for (auto& x : a) x = it % 7 == 0 ? M : rnd(0, M);
        for (int i = 0; i < n; i++) neg[i] = it % 2 ? a[i] : -a[i];
        MergeSortTree m(neg); CascadingTree c(neg); WaveletMatrix w(a, B);
        for (int q = 0; q < 40; q++) {
            int l = rnd(0, n), r = rnd(l, n);
            vector<int> s(a.begin() + l, a.begin() + r), t(neg.begin() + l, neg.begin() + r);
            sort(s.begin(), s.end()); sort(t.begin(), t.end());
            for (int v : {(int)rnd(0, M), n ? a[rnd(0, n - 1)] : 0, INT_MAX, INT_MIN, -(int)rnd(0, M), 1}) {
                int e = lower_bound(t.begin(), t.end(), v) - t.begin();
                CHECK(m.countLess(l, r, v) == e && c.countLess(l, r, v) == e);
                CHECK(w.countLess(l, r, v) == lower_bound(s.begin(), s.end(), v) - s.begin());
            }
            for (int k = 0; k < r - l; k++) CHECK(w.kth(l, r, k) == s[k]);
        }
    }
    int n = 1000000;
    vector<int> a(n);
    for (auto& x : a) x = rnd(0, (1 << 30) - 1);
    auto now = [] { return chrono::steady_clock::now(); };
    auto show = [&](const char* s, auto t) {
        cerr << s << " " << chrono::duration<double>(now() - t).count() << "\n"; };
    auto t0 = now(); WaveletMatrix w(a, 30); show("wm build", t0);
    t0 = now(); MergeSortTree m(a); show("mst build", t0);
    t0 = now(); CascadingTree c(a); show("fc build", t0);
    vector<array<int, 3>> q(300000);
    for (auto& [l, r, v] : q) { l = rnd(0, n - 1); r = rnd(l + 1, n); v = rnd(0, 1 << 30); }
    long long s1 = 0, s2 = 0, s3 = 0;
    t0 = now(); for (auto& [l, r, v] : q) s1 += w.countLess(l, r, v); show("wm", t0);
    t0 = now(); for (auto& [l, r, v] : q) s2 += m.countLess(l, r, v); show("mst", t0);
    t0 = now(); for (auto& [l, r, v] : q) s3 += c.countLess(l, r, v); show("fc", t0);
    CHECK(s1 == s2 && s2 == s3);
    for (auto& [l, r, v] : q) {
        int k = v % (r - l), x = w.kth(l, r, k);
        CHECK(w.countLess(l, r, x) <= k && w.countLess(l, r, x + 1) > k);
    }
}
