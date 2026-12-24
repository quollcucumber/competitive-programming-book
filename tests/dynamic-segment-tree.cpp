#include "dynamic-segment-tree/sparse_sum.hpp"
#include "dynamic-segment-tree/sparse_range_add.hpp"
#include "dynamic-segment-tree/count_forest.hpp"
#include "dynamic-segment-tree/split.hpp"
#include "dynamic-segment-tree/subtree_smaller.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937_64 rng(1);
    auto R = [&](ll n) { return (ll)(rng() % n); };
    for (int it = 0; it < 4000; it++) {
        int C = 1 + R(17);
        SparseSum s(C); SparseRangeAdd ra(C);
        vector<ll> a(C), b(C);
        for (int q = 0; q < 25; q++) {
            int p = R(C); ll v = R(21) - 10; s.add(p, v); a[p] += v;
            int l = R(C + 1), r = R(C + 1); if (l > r) swap(l, r);
            v = R(21) - 10; ra.add(l, r, v);
            for (int i = l; i < r; i++) b[i] += v;
            l = R(C + 1); r = R(C + 1); if (l > r) swap(l, r);
            CHECK(s.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            CHECK(ra.sum(l, r) == accumulate(b.begin() + l, b.begin() + r, 0LL));
        }
    }
    {   // node counts and values quoted in the chapter
        SparseSum s(8); s.add(5, 3); CHECK(s.t.size() == 5); s.add(6, 2); CHECK(s.t.size() == 7);
        CHECK(s.sum(4, 6) == 3);
    }
    for (int it = 0; it < 4000; it++) {
        int C = 1 + R(12), m = 1 + R(5);
        CountForest f(C);
        vector<int> root(m); vector<multiset<int>> S(m);
        for (int q = 0; q < 40; q++) {
            int i = R(m), j = R(m), op = R(5);
            if (op <= 1) { int k = R(C); root[i] = f.merge(root[i], f.single(k)); S[i].insert(k); }
            else if (op == 2 && i != j) {
                root[i] = f.merge(root[i], root[j]); root[j] = 0;
                S[i].insert(S[j].begin(), S[j].end()); S[j].clear();
            } else if (op >= 3 && i != j) {   // move the upper part of i into j
                pair<int,int> p; multiset<int> lo, hi;
                if (op == 3) {
                    ll k = R(S[i].size() + 1); p = splitByRank(f, root[i], k);
                    ll c = 0; for (int x : S[i]) (c++ < k ? lo : hi).insert(x);
                } else {
                    int k = R(C + 1); p = splitByKey(f, root[i], k);
                    for (int x : S[i]) (x < k ? lo : hi).insert(x);
                }
                root[i] = p.first; S[i] = lo;
                root[j] = f.merge(root[j], p.second); S[j].insert(hi.begin(), hi.end());
            }
            set<int> reach;
            for (int z = 0; z < m; z++) {
                vector<int> v(S[z].begin(), S[z].end());
                CHECK(f.t[root[z]].cnt == (ll)v.size());
                for (int k = 0; k < (int)v.size(); k++) CHECK(f.kth(root[z], k) == v[k]);
                for (int k = 0; k <= C; k++)
                    CHECK(f.countLess(root[z], k) == lower_bound(v.begin(), v.end(), k) - v.begin());
                function<void(int)> dfs = [&](int x) {
                    if (!x) return;
                    CHECK(reach.insert(x).second);           // trees never share nodes
                    dfs(f.t[x].left); dfs(f.t[x].right);
                };
                dfs(root[z]);
            }
            CHECK(reach.size() + f.unused.size() + 1 == f.t.size());   // no leaks
        }
    }
    for (int it = 0; it < 3000; it++) {
        int n = 1 + R(9), C = 1 + R(6);
        vector<int> p(n, -1), v(n);
        for (int i = 0; i < n; i++) { if (i) p[i] = R(i); v[i] = R(C); }
        auto res = smallerInSubtree(p, v, C);
        for (int i = 0; i < n; i++) {
            ll c = 0;
            for (int u = 0; u < n; u++) {
                int w = u; while (w > i) w = p[w];
                c += w == i && v[u] < v[i];
            }
            CHECK(c == res[i]);
        }
    }
    {   // big
        int q = 200000; ll C = 1000000000000000000LL;
        SparseSum s(C); ll tot = 0;
        for (int i = 0; i < q; i++) { ll v = R(1000); tot += v; s.add(R(C), v); }
        CHECK(s.sum(0, C) == tot);
        SparseRangeAdd ra(1000000000);
        for (int i = 0; i < q; i++) { ll l = R(1000000000), r = R(1000000000); if (l > r) swap(l, r);
            ra.add(l, r, 1); ra.sum(l / 2, r); }
        for (int type = 0; type < 2; type++) {
            int n = 200000; vector<int> p(n, -1), v(n);
            for (int i = 0; i < n; i++) { if (i) p[i] = type ? i - 1 : R(i); v[i] = R(n); }
            smallerInSubtree(p, v, n);
        }
        CountForest f(1000000); int root = 0;
        for (int i = 0; i < q; i++) root = f.merge(root, f.single(R(1000000)));
        for (int i = 0; i < q; i++) {
            auto [a, b] = splitByRank(f, root, R(q));
            root = f.merge(a, b);
        }
        CHECK(f.t[root].cnt == q);
    }
}
