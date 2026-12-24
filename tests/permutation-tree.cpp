#include "permutation-tree/leftmost_zero.hpp"
#include "permutation-tree/permutation_tree.hpp"
#include "permutation-tree/separable.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
void dump(const PermutationTree& T, int v, const vector<int>& p, int d = 0) {
    auto& x = T.t[v]; cerr << string(2 * d, ' ') << "[" << x.l << "," << x.r << "] values " << x.lo << ".." << x.hi << (x.child.empty() ? " leaf" : x.join ? " join" : " cut") << "\n";
    for (int c : x.child) dump(T, c, p, d + 1);
}
void test(const vector<int>& p) {
    int n = p.size(); set<pair<int,int>> all, strong, got, nodes;
    for (int l = 0; l < n; l++) { int a = p[l], b = p[l]; for (int r = l; r < n; r++) { a = min(a, p[r]); b = max(b, p[r]); if (b - a == r - l) all.insert({l, r}); } }
    for (auto [l, r] : all) { bool ok = true; for (auto [a, b] : all) if ((a < l && l <= b && b < r) || (l < a && a <= r && r < b)) ok = false; if (ok) strong.insert({l, r}); }
    PermutationTree T(p);
    CHECK((int)T.t.size() <= 2 * n);
    vector<int> seen(T.t.size()); int visited = 0;
    function<void(int)> go = [&](int v) {
        auto& x = T.t[v]; CHECK(!seen[v]++); visited++;
        CHECK(nodes.insert({x.l, x.r}).second); CHECK(got.insert({x.l, x.r}).second);
        CHECK(x.hi - x.lo == x.r - x.l); CHECK(*min_element(p.begin()+x.l, p.begin()+x.r+1) == x.lo);
        int k = x.child.size(); if (!k) { CHECK(x.l == x.r); return; }
        CHECK(k >= 2 && (x.join || k >= 4)); CHECK(T.t[x.child[0]].l == x.l && T.t[x.child[k-1]].r == x.r);
        for (int i = 1; i < k; i++) CHECK(T.t[x.child[i]].l == T.t[x.child[i-1]].r + 1);
        if (x.join) for (int i = 0; i < k; i++) for (int j = i + 1; j < k; j++) if (j - i + 1 < k) CHECK(got.insert({T.t[x.child[i]].l, T.t[x.child[j]].r}).second);
        for (int c : x.child) go(c);
    };
    go(T.root); CHECK(visited == (int)T.t.size());
    CHECK(nodes == strong); CHECK(got == all);
    bool pat = false;
    for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) for (int c = b + 1; c < n; c++) for (int d = c + 1; d < n; d++) {
        pat |= p[c] < p[a] && p[a] < p[d] && p[d] < p[b]; pat |= p[b] < p[d] && p[d] < p[a] && p[a] < p[c]; }
    CHECK(isSeparable(p) == !pat);
}
int main() {
    mt19937 rng(7);
    for (int n = 1; n <= 7; n++) { vector<int> p(n); iota(p.begin(), p.end(), 0); do test(p); while (next_permutation(p.begin(), p.end())); }
    for (int it = 0; it < 6000; it++) {
        int n = 1 + rng() % 16; vector<int> p(n); iota(p.begin(), p.end(), 0);
        if (it % 2) { for (int k = rng() % 12; k--;) { int l = rng() % n, r = l + rng() % (n - l); reverse(p.begin() + l, p.begin() + r + 1); } }
        else shuffle(p.begin(), p.end(), rng);
        test(p);
    }
    for (int it = 0; it < 2000; it++) { int n = 1 + rng() % 12; LeftmostZero s(n); vector<int> a(n, 0);
        for (int q = 0; q < 20; q++) { int l = rng() % n, r = l + rng() % (n - l), x = rng() % 5; s.add(l, r, x); for (int i = l; i <= r; i++) a[i] += x;
            int m = *min_element(a.begin(), a.end()); s.add(0, n - 1, -m); for (int& v : a) v -= m;
            CHECK(s.leftmost() == find(a.begin(), a.end(), 0) - a.begin()); } }
    { vector<int> p{1,3,0,2,4,7,6,5}; PermutationTree T(p); dump(T, T.root, p); }
    for (int mode = 0; mode < 4; mode++) { int n = 500000; vector<int> p(n); iota(p.begin(), p.end(), 0);
        if (mode == 1) reverse(p.begin(), p.end());
        if (mode == 2) shuffle(p.begin(), p.end(), rng);
        if (mode == 3) for (int i = 0; i + 1 < n; i += 2) swap(p[i], p[i + 1]);
        auto t = clock(); PermutationTree T(p); double e = double(clock() - t) / CLOCKS_PER_SEC; cerr << "big " << e << " nodes " << T.t.size() << "\n"; CHECK(e < 3); }
}
