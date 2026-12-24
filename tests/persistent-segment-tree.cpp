#include "persistent-segment-tree/persistent_sum.hpp"
#include "persistent-segment-tree/persistent_array.hpp"
#include "persistent-segment-tree/persistent_count.hpp"
#include "persistent-segment-tree/range_kth.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937_64 rng(5);
long long rnd(long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); }
int main() {
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 9);
        long long M = it % 3 ? 5 : 1000000000000LL;
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-M, M);
        PersistentSum p(n);
        PersistentArray<long long> q(n);
        vector<vector<long long>> A{a}, B{vector<long long>(n, 0)};
        vector<int> ra{p.build(a)}, rb{0};
        for (int s = 0; s < 25; s++) {
            int i = rnd(0, (int)A.size() - 1), pos = rnd(0, n - 1);
            long long v = rnd(-M, M);
            auto x = A[i]; x[pos] = v; A.push_back(x); ra.push_back(p.set(ra[i], pos, v));
            auto y = B[i]; y[pos] = v; B.push_back(y); rb.push_back(q.set(rb[i], pos, v));
        }
        for (size_t i = 0; i < A.size(); i++) {
            for (int j = 0; j < n; j++) CHECK(q.get(rb[i], j) == B[i][j]);
            for (int l = 0; l <= n; l++) for (int r = l; r <= n; r++)
                CHECK(p.sum(ra[i], l, r) == accumulate(A[i].begin() + l, A[i].begin() + r, 0LL));
        }
    }
    {   PersistentArray<string> q(3); int a = q.set(0, 1, "x"), b = q.set(a, 1, "y");
        CHECK(q.get(a, 1) == "x" && q.get(b, 1) == "y" && q.get(0, 1) == ""); }
    { RangeKth e({}); CHECK(e.countLess(0, 0, 5) == 0); }
    for (int it = 0; it < 3000; it++) {
        int n = rnd(1, 12);
        long long M = it % 3 == 0 ? 0 : it % 3 == 1 ? 5 : 1000000000000000000LL;
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-M, M);
        RangeKth d(a);
        for (int l = 0; l <= n; l++) for (int r = l; r <= n; r++) {
            vector<long long> s(a.begin() + l, a.begin() + r);
            sort(s.begin(), s.end());
            for (int k = 0; k < r - l; k++) CHECK(d.kth(l, r, k) == s[k]);
            for (long long v : {a[0], a[n / 2] + 1, -M - 1, M + 1, 0LL})
                CHECK(d.countLess(l, r, v) == lower_bound(s.begin(), s.end(), v) - s.begin());
        }
    }
    for (int it = 0; it < 2000; it++) {             // k-th on a tree path
        int n = rnd(1, 10), C = rnd(1, 6);
        vector<int> par(n, -1), val(n), root(n);
        PersistentCount pc(C);
        for (int v = 0; v < n; v++) {
            if (v) par[v] = rnd(0, v - 1);
            val[v] = rnd(0, C - 1);
            root[v] = pc.insert(v ? root[par[v]] : 0, val[v]);
        }
        for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) {
            vector<int> path; int x = u, y = v;
            while (x != y) { int& z = x > y ? x : y; path.push_back(val[z]); z = par[z]; }
            path.push_back(val[x]);
            sort(path.begin(), path.end());
            int up = par[x] < 0 ? 0 : root[par[x]];
            for (size_t k = 0; k < path.size(); k++)
                CHECK(pc.kth({root[u], root[v]}, {root[x], up}, k) == path[k]);
        }
    }
    {   int n = 200000;
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-1000000000, 1000000000);
        RangeKth d(a);
        long long h = 0;
        for (int i = 0; i < n; i++) {
            int l = rnd(0, n - 1), r = rnd(l + 1, n);
            int k = rnd(0, r - l - 1);
            long long v = d.kth(l, r, k);
            CHECK(d.countLess(l, r, v) <= k && d.countLess(l, r, v + 1) > k);
            h ^= v;
        }
        PersistentSum p(n); PersistentArray<int> q(n);
        int x = p.build(a), y = 0;
        long long s = accumulate(a.begin(), a.end(), 0LL);
        for (int i = 0; i < n; i++) {
            int pos = rnd(0, n - 1); s += i - a[pos]; a[pos] = i;
            x = p.set(x, pos, i); y = q.set(y, pos, i);
            CHECK(p.sum(x, 0, n) == s && q.get(y, pos) == i);
        }
        CHECK(h != 1);
    }
}
