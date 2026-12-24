#include "treap/treap.hpp"
#include "treap/implicit_treap.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

int height(const vector<Treap::Node>& a, int t) {
    return t ? 1 + max(height(a, a[t].left), height(a, a[t].right)) : 0;
}
void checkHeap(const Treap& t) {
    function<void(int)> go = [&](int v) {
        for (int c : {t.a[v].left, t.a[v].right}) if (c) { CHECK(t.a[c].prio <= t.a[v].prio); go(c); }
    };
    if (t.root) go(t.root);
}
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        Treap t; vector<ll> m;
        int range = 1 + rng() % 15;
        for (int q = 0; q < 60; q++) {
            ll x = (int)(rng() % range) - 5;
            auto pos = lower_bound(m.begin(), m.end(), x);
            if (rng() % 5 < 3) { t.insert(x); m.insert(pos, x); }
            else { t.erase(x); if (pos != m.end() && *pos == x) m.erase(pos); }
            CHECK(t.a[t.root].size == (int)m.size());
            for (ll y = -7; y < 13; y++)
                CHECK(t.countLess(y) == lower_bound(m.begin(), m.end(), y) - m.begin());
            for (int k = 0; k < (int)m.size(); k++) CHECK(t.kth(k) == m[k]);
            checkHeap(t);
        }
        SequenceTreap s; vector<ll> a;
        for (int q = 0; q < 60; q++) {
            int n = a.size(), l = rng() % (n + 1), r = rng() % (n + 1), op = rng() % 6;
            if (l > r) swap(l, r);
            ll v = (int)(rng() % 21) - 10;
            if (op <= 1) { s.insert(l, v); a.insert(a.begin() + l, v); }
            else if (op == 2 && r - l < 4) { s.erase(l, r); a.erase(a.begin() + l, a.begin() + r); }
            else if (op == 3) { s.reverse(l, r); reverse(a.begin() + l, a.begin() + r); }
            else if (op == 4) { s.add(l, r, v); for (int i = l; i < r; i++) a[i] += v; }
            else CHECK(s.sum(l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
            if (q % 7 == 0) { vector<ll> out; s.write(s.root, out); CHECK(out == a); }
        }
        vector<ll> out; s.write(s.root, out); CHECK(out == a);
    }
    int n = 200000;
    {
        Treap t; double sum = 0; int worst = 0;
        for (int i = 0; i < n; i++) t.insert(i);  // sorted order
        worst = height(t.a, t.root);
        function<void(int, int)> go = [&](int v, int d) { if (v) { sum += d; go(t.a[v].left, d + 1); go(t.a[v].right, d + 1); } };
        go(t.root, 0);
        cout << "height " << worst << " mean depth " << sum / n << "\n";
        CHECK(worst < 80);
        for (int i = 0; i < n; i++) { CHECK(t.countLess(i) == i); CHECK(t.kth(i) == i); }
        for (int i = 0; i < n; i++) t.erase(i);
        CHECK(t.a[t.root].size == 0);
    }
    auto start = clock();
    SequenceTreap s;
    for (int i = 0; i < n; i++) s.insert(i, i);
    for (int q = 0; q < n; q++) {
        int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
        if (q % 3 == 0) s.reverse(l, r); else if (q % 3 == 1) s.add(l, r, 1); else s.sum(l, r);
    }
    cout << "sequence " << double(clock() - start) / CLOCKS_PER_SEC << "s\n";
}
