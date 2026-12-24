#include "kinetic-segment-tree/duel.hpp"
#include "kinetic-segment-tree/kinetic_tree.hpp"
#include "kinetic-segment-tree/range_clock.hpp"
#include "kinetic-segment-tree/growing_subarray.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(3);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
double t0; void lap(const char* s) { cerr << s << " " << now() - t0 << "\n"; t0 = now(); }
int main() {
    {   // the worked example
        KineticTree k({{0, 8}, {1, 5}, {3, 1}, {2, 2}});
        CHECK(k.t[1].next == 1 && k.t[2].next == 3 && k.t[3].next == 1 && k.query(0, 4) == 8);
        k.advance(2); CHECK(k.t[1].next == 3 && k.t[3].best.a == 3 && k.t[1].best.a == 0 && k.query(2, 4) == 7);
        k.advance(4); CHECK(k.t[1].next == NEVER && k.query(0, 4) == 13 && k.query(0, 2) == 9);
    }
    for (int it = 0; it < 8000; it++) {
        int n = rnd(1, 12); long long A = it % 3 == 0 ? 2 : it % 3 == 1 ? 8 : 1000000, B = it % 2 ? 10 : 1000000000000LL, T = it % 2 ? 3 : 200000;
        vector<KineticTree::Line> f(n); vector<Mover> m(n); vector<long long> s(n);
        for (int i = 0; i < n; i++) f[i] = {rnd(-A, A), rnd(-B, B)}, m[i] = {rnd(-A, A), rnd(-B, B)}, s[i] = rnd(-B, B);
        KineticTree k(f); RangeClock c(m); GrowingSubarray g(s); long long time = 0;
        for (int q = 0; q < 40; q++) {
            if (rnd(0, 1)) k.advance(time += rnd(0, T));
            if (rnd(0, 2) == 0) { int i = rnd(0, n - 1); f[i] = {rnd(-A, A), rnd(-B, B)}; k.set(i, f[i]); }
            int l = rnd(0, n), r = rnd(l, n); long long x = rnd(0, T), d = rnd(-B, B);
            if (rnd(0, 1)) d = 0;
            c.advance(l, r, x, d); for (int i = l; i < r; i++) m[i].v += m[i].a * x + d;
            x = rnd(0, 1) ? x : rnd(0, B / 4); g.add(l, r, x); for (int i = l; i < r; i++) s[i] += x;
            l = rnd(0, n - 1); r = rnd(l + 1, n);
            long long e1 = LLONG_MIN, e2 = e1, e3 = e1;
            for (int i = l; i < r; i++) { e1 = max(e1, f[i].a * time + f[i].b); e2 = max(e2, m[i].v); long long u = 0; for (int j = i; j < r; j++) e3 = max(e3, u += s[j]); }
            CHECK(k.query(l, r) == e1); CHECK(c.query(l, r) == e2); CHECK(g.query(l, r) == e3);
        }
    }
    const int n = 200000; long long h = 0; t0 = now();
    for (int kind = 0; kind < 2; kind++) {   // 0: tangents of a parabola, 1: random
        vector<KineticTree::Line> f(n); vector<int> p(n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
        for (int i = 0; i < n; i++) { long long k = p[i]; f[i] = kind ? KineticTree::Line{rnd(-1000000, 1000000), rnd(-1e12, 1e12)} : KineticTree::Line{2 * k, -k * k}; }
        KineticTree k(f);
        for (int q = 0; q < n; q++) { k.advance(q); if (!kind) CHECK(k.query(0, n) == (long long)q * q); else { int l = rnd(0, n - 1); h += k.query(l, rnd(l + 1, n)); } }
        lap("advance only");
        KineticTree w(f);
        for (int q = 0; q < n; q++) { w.advance(q); int i = rnd(0, n - 1); long long s = rnd(0, n); w.set(i, {2 * s, -s * s}); h += w.query(0, n); }
        lap("advance and set");
        vector<Mover> m(n); for (int i = 0; i < n; i++) m[i] = {f[i].a, f[i].b};
        RangeClock c(m);
        for (int q = 0; q < n; q++) { int l = rnd(0, n - 1), r = rnd(l + 1, n); c.advance(l, r, rnd(0, 10), rnd(-1000, 1000)); h += c.query(l, r); }
        lap("range clock");
        vector<long long> s(n); for (auto& x : s) x = rnd(-1000000000, kind ? 1000000000 : 0);
        GrowingSubarray g(s);
        for (int q = 0; q < n; q++) { int l = rnd(0, n - 1), r = rnd(l + 1, n); g.add(l, r, rnd(0, kind ? 100 : 20000)); h += g.query(l, r); }
        lap("subarray");
    }
    CHECK(h != 1);
}
