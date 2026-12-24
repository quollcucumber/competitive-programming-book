#include "bst-order-statistics/bst.hpp"
#include "bst-order-statistics/avl.hpp"
#include "bst-order-statistics/closest_pair_set.hpp"
#include "bst-order-statistics/ordered_set.hpp"
#include "bst-order-statistics/count_trie.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

template <class T> void checkTree(T& t, bool balanced) {
    function<int(int)> go = [&](int v) -> int {
        if (!v) return 0;
        int l = go(t.a[v].left), r = go(t.a[v].right);
        if (balanced) CHECK(abs(l - r) <= 1);
        CHECK(t.a[v].height == 1 + max(l, r));
        return 1 + max(l, r);
    };
    go(t.root);
}

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        Bst b; Avl v; OrderedMultiset p; CountTrie c(5); GapSet g;
        vector<ll> m; set<ll> distinct;
        int range = 1 + rng() % 32;
        for (int q = 0; q < 60; q++) {
            ll x = rng() % range;
            auto pos = lower_bound(m.begin(), m.end(), x);
            bool have = pos != m.end() && *pos == x;
            if (rng() % 5 < 3) {
                b.insert(x); v.insert(x); p.insert(x); c.add(x, 1); g.insert(x);
                m.insert(pos, x); distinct.insert(x);
            } else {
                b.erase(x); v.erase(x); p.erase(x); if (have) c.add(x, -1);
                if (have) m.erase(pos);
                g.erase(x); distinct.erase(x);
            }
            CHECK(b.size() == (int)m.size() && v.size() == b.size() && p.size() == b.size());
            for (ll y = 0; y < 32; y++) {
                int want = lower_bound(m.begin(), m.end(), y) - m.begin();
                CHECK(b.countLess(y) == want && v.countLess(y) == want);
                CHECK(p.countLess(y) == want && c.countLess(y) == want);
            }
            for (int k = 0; k < (int)m.size(); k++)
                CHECK(b.kth(k) == m[k] && v.kth(k) == m[k] && p.kth(k) == m[k] && c.kth(k) == m[k]);
            ll gap = -1, last = -1;
            for (ll y : distinct) {
                if (last >= 0 && (gap < 0 || y - last < gap)) gap = y - last;
                last = y;
            }
            CHECK(gap == g.smallestGap());
            checkTree(b, false); checkTree(v, true);
        }
    }
    {
        Bst b; b.insert(-(ll)4e18); b.insert((ll)4e18); b.insert(0);
        CHECK(b.kth(0) == -(ll)4e18 && b.countLess((ll)4e18) == 2);
    }
    {   // numbers quoted in the chapter
        Bst b; for (int i = 1; i <= 1000; i++) b.insert(i);
        CHECK(b.a[b.root].height == 1000);
        Avl v; for (int i = 1; i <= 1000000; i++) v.insert(i);
        cout << "avl sorted 1e6 height " << v.a[v.root].height << "\n";
        CHECK(v.a[v.root].height == 20);
        ll total = 0;
        for (int r = 0; r < 10; r++) {
            Bst w; vector<int> p(100000); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
            for (int x : p) w.insert(x);
            total += w.a[w.root].height;
        }
        cout << "random 1e5 mean height " << total / 10.0 << "\n";
    }
    int n = 200000;
    Avl v; OrderedMultiset p; CountTrie c(30); GapSet g;
    for (int i = 0; i < n; i++) { ll x = rng() >> 2; v.insert(x); p.insert(x); c.add(x, 1); g.insert(x); }
    for (int i = 0; i < n; i++) {
        ll x = rng() >> 2; int k = rng() % n;
        CHECK(v.countLess(x) == p.countLess(x) && c.countLess(x) == p.countLess(x));
        CHECK(v.kth(k) == p.kth(k) && c.kth(k) == p.kth(k));
    }
}
