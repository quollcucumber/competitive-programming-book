#include "segment-tree-beats/chmin_sum.hpp"
#include "segment-tree-beats/beats.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(7);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
int main() {
    for (int it = 0; it < 6000; it++) {
        int n = rnd(1, 14);
        long long M = it % 4 == 0 ? 1 : it % 4 == 1 ? 4 : it % 4 == 2 ? 30 : 1000000000000LL;
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-M, M);
        auto b = a;
        ChminSum s(a); Beats t(b);
        for (int q = 0; q < 60; q++) {
            int l = rnd(0, n), r = rnd(l, n), op = rnd(0, 2);
            long long v = rnd(-M, M);
            s.chmin(l, r, v);
            for (int i = l; i < r; i++) a[i] = min(a[i], v);
            if (rnd(0, 3) == 0) { a.assign(n, 0); for (auto& x : a) x = rnd(-M, M); s = ChminSum(a); }
            t.update(Beats::Op(op), l, r, v);
            for (int i = l; i < r; i++) b[i] = op == 0 ? min(b[i], v) : op == 1 ? max(b[i], v) : b[i] + v;
            l = rnd(0, n); r = rnd(l, n);
            CHECK(s.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            CHECK(t.sum(l, r) == accumulate(b.begin() + l, b.begin() + r, 0LL));
            CHECK(t.t[1].mx == *max_element(b.begin(), b.end()));
            CHECK(t.t[1].mn == *min_element(b.begin(), b.end()));
        }
    }
    for (int kind = 0; kind < 3; kind++) {
        int n = 200000;
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-1000000000000LL, 1000000000000LL);
        Beats t(a); ChminSum s(a);
        auto t0 = chrono::steady_clock::now();
        long long h = 0;
        for (int q = 0; q < 200000; q++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n), op = rnd(0, 3);
            long long v = rnd(-1000000000000LL, 1000000000000LL);
            if (kind == 1) { op = q % 3; if (op == 2) { r = l + 1; } else { l = 0; r = n; } }
            if (kind == 2) { op = q % 2 ? 2 : 0; r = min(n, l + 500); v /= 1000; }
            if (op == 3) h += t.sum(l, r); else t.update(Beats::Op(op), l, r, v);
            s.chmin(l, r, v); h += s.sum(l, r);
        }
        CHECK(h != 1);
        cerr << chrono::duration<double>(chrono::steady_clock::now() - t0).count() << "\n";
    }
}
