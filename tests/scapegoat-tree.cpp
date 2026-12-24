#include "scapegoat-tree/scapegoat.hpp"
#include "scapegoat-tree/order_list.hpp"
#include "scapegoat-tree/log_method.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

int depth(const Scapegoat& s, int t) { return t ? 1 + max(depth(s, s.a[t].left), depth(s, s.a[t].right)) : 0; }
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        Scapegoat t; vector<ll> m;
        int range = 1 + rng() % 15;
        for (int q = 0; q < 80; q++) {
            ll x = (int)(rng() % range) - 5;
            auto pos = lower_bound(m.begin(), m.end(), x);
            bool have = pos != m.end() && *pos == x;
            if (rng() % 7 < 4) { t.insert(x); m.insert(pos, x); }
            else { CHECK(t.erase(x) == have); if (have) m.erase(pos); }
            CHECK(t.size() == (int)m.size());
            for (int v = 1; v < (int)t.a.size(); v++) if (!count(t.freeList.begin(), t.freeList.end(), v)) CHECK(!t.tooHeavy(v));
            for (ll y = -7; y < 13; y++) CHECK(t.countLess(y) == lower_bound(m.begin(), m.end(), y) - m.begin());
            for (int k = 0; k < (int)m.size(); k++) CHECK(t.kth(k) == m[k]);
        }
        OrderList o; vector<int> a{0};
        for (int q = 0; q < 60; q++) {
            int p = rng() % 3 ? rng() % a.size() : 0;
            int id = o.insertAfter(a[p]); a.insert(a.begin() + p + 1, id);
            for (int i = 0; i + 1 < (int)a.size(); i++) CHECK(o.before(a[i], a[i + 1]) && !o.before(a[i + 1], a[i]));
        }
        GrowingDistanceSum g; vector<ll> b;
        for (int q = 0; q < 40; q++) {
            ll x = (int)(rng() % 41) - 20; g.insert(x); b.push_back(x);
            ll y = (int)(rng() % 61) - 30, want = 0; for (ll s : b) want += llabs(y - s);
            CHECK(g.query(y) == want);
        }
    }
    CHECK(GrowingDistanceSum().query(5) == 0);
    int n = 200000;
    for (int kind = 0; kind < 3; kind++) {
        auto start = clock(); Scapegoat s; vector<ll> v;
        for (int i = 0; i < n; i++) { ll x = kind == 0 ? i : kind == 1 ? (ll)rng() : 7; s.insert(x); v.push_back(x); }
        int d = depth(s, s.root); CHECK(d <= 35 + 1);
        for (int i = 0; i < n; i++) CHECK(s.kth(s.countLess(v[i])) == v[i]);
        for (ll x : v) CHECK(s.erase(x));
        CHECK(s.size() == 0);
        cout << "scapegoat kind " << kind << " depth " << d << " " << double(clock() - start) / CLOCKS_PER_SEC << "s\n";
    }
    for (int kind = 0; kind < 3; kind++) {
        auto start = clock(); OrderList o; vector<int> chain;
        for (int i = 0; i < n; i++) o.insertAfter(kind == 0 ? 0 : kind == 1 ? i : rng() % (i + 1));
        o.order.clear(); o.collect(o.root); CHECK((int)o.order.size() == n + 1);
        for (int i = 0; i < n; i++) CHECK(o.before(o.order[i], o.order[i + 1]));
        if (kind == 0) for (int i = 1; i < n; i++) CHECK(o.before(i + 1, i));
        if (kind == 1) for (int i = 0; i < n; i++) CHECK(o.before(i, i + 1));
        cout << "order " << double(clock() - start) / CLOCKS_PER_SEC << "s\n";
    }
    auto start = clock(); GrowingDistanceSum g; ll x = 0;
    for (int i = 0; i < n; i++) { g.insert(rng() % 1000000); x ^= g.query(rng() % 1000000); }
    cout << "log method " << double(clock() - start) / CLOCKS_PER_SEC << "s " << (x & 1) << "\n";
}
