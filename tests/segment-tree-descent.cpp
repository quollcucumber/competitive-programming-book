#include "segment-tree-descent/kth.hpp"
#include "segment-tree-descent/first_from.hpp"
#include "segment-tree-descent/max_right.hpp"
#include "segment-tree-descent/prefix_maxima.hpp"
#include "segment-tree-descent/closest_equal.hpp"
#include "segment-tree-descent/consecutive_blocks.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
static double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

struct SumM { using T = ll; static T e() { return 0; } static T op(T a, T b) { return a + b; } };
struct Cat { using T = string; static T e() { return ""; } static T op(const T& a, const T& b) { return a + b; } };
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 5000; it++) {
        int n = rng() % 20, V = 1 + rng() % 12;
        vector<int> c(n); vector<ll> a(n), s(n); vector<string> str(n);
        for (auto& x : c) x = rng() % 3;
        for (auto& x : a) x = rng() % V;
        for (auto& x : s) x = rng() % 5;
        for (int i = 0; i < n; i++) str[i] = string(1, 'a' + rng() % 3);
        SegTree<Count> t(c); FirstFinder ff(a); SegTree<SumM> st(s); PrefixMaxima pm(a); SegTree<Cat> ct(str);
        for (int k = 0; k < 20; k++) {
            if (n) {
                int p = rng() % n; c[p] = rng() % 3; t.set(p, c[p]);
                p = rng() % n; a[p] = rng() % V; ff.set(p, a[p]); pm.set(p, a[p]);
                p = rng() % n; s[p] = rng() % 5; st.set(p, s[p]);
            }
            int need = 1 + rng() % 25, p = 0, left = need;
            while (p < n && c[p] < left) left -= c[p++];
            CHECK(kthItem(t, need) == (p < n ? p : -1));
            int l = rng() % (n + 1), r = rng() % (n + 1); ll x = rng() % (V + 1);
            for (p = l; p < n && a[p] < x;) p++;
            CHECK(ff.first(l, x) == (p < n ? p : -1));
            ll lim = rng() % 40, sum = 0;
            for (p = l; p < n && sum + s[p] <= lim;) sum += s[p++];
            CHECK(maxRight(st, l, [&](ll z) { return z <= lim; }) == p);
            string all = ct.query(l, n), pat = all.substr(0, rng() % (all.size() + 1));
            if (rng() % 2) pat += 'b';
            p = 0; while (p < (int)pat.size() && l + p < n && pat[p] == str[l + p][0]) p++;
            CHECK(maxRight(ct, l, [&](const string& z) { return pat.compare(0, z.size(), z) == 0; }) == l + p);
            if (l > r) swap(l, r);
            int cnt = 0; ll h = LLONG_MIN;
            for (int i = l; i < r; i++) if (a[i] > h) h = a[i], cnt++;
            CHECK(pm.count(l, r) == cnt);
        }
        vector<int> b(n), perm(n); for (auto& x : b) x = rng() % n;
        vector<pair<int, int>> qs;
        for (int k = 0; k < 10; k++) { int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r); qs.push_back({l, r}); }
        auto res = closestEqual(b, qs);
        for (int k = 0; k < 10; k++) {
            int best = INT_MAX;
            for (int i = qs[k].first; i < qs[k].second; i++) for (int j = i + 1; j < qs[k].second; j++) if (b[i] == b[j]) best = min(best, j - i);
            CHECK(res[k] == best);
        }
        iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        if (rng() % 2) for (int k = 0; k < n; k++) if (k + 1 < n && rng() % 2) sort(perm.begin() + k, perm.begin() + min(n, k + 3));
        ll good = 0;
        for (int i = 0; i < n; i++) { int lo = n, hi = -1; for (int j = i; j < n; j++) { lo = min(lo, perm[j]); hi = max(hi, perm[j]); good += hi - lo == j - i; } }
        CHECK(countConsecutiveBlocks(perm) == good);
    }
    double t0 = now();
    int n = 300000; vector<int> id(n); iota(id.begin(), id.end(), 0);
    CHECK(countConsecutiveBlocks(id) == (ll)n * (n + 1) / 2);
    shuffle(id.begin(), id.end(), rng); countConsecutiveBlocks(id);
    vector<ll> a(n); for (int i = 0; i < n; i++) a[i] = i;
    PrefixMaxima pm(a); CHECK(pm.count(0, n) == n);
    for (int i = 0; i < n; i++) { pm.set(rng() % n, rng() % n); pm.count(rng() % n, n); }
    vector<int> b(n); vector<pair<int, int>> qs(n);
    for (auto& x : b) x = rng() % n;
    for (auto& q : qs) { q = {rng() % n, rng() % n}; if (q.first > q.second) swap(q.first, q.second); }
    closestEqual(b, qs);
    SegTree<Count> t(vector<int>(n, 1)); FirstFinder ff(a);
    for (int i = 0; i < n; i++) { CHECK(kthItem(t, i + 1) == i); CHECK(ff.first(i / 2, i) == i); CHECK(maxRight(t, i / 2, [&](int c) { return c <= i / 3; }) == i / 2 + i / 3); }
    cerr << "big: " << now() - t0 << " s\n"; CHECK(now() - t0 < 10);
}
