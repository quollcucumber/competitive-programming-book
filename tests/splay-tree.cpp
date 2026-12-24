#include "splay-tree/splay.hpp"
#include "splay-tree/splay_set.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        SplaySet t; vector<ll> m;
        int range = 1 + rng() % 15;
        for (int q = 0; q < 60; q++) {
            ll x = (int)(rng() % range) - 5;
            auto pos = lower_bound(m.begin(), m.end(), x);
            bool have = pos != m.end() && *pos == x;
            if (rng() % 5 < 3) { t.insert(x); m.insert(pos, x); }
            else { CHECK(t.erase(x) == have); if (have) m.erase(pos); }
            CHECK(t.a[t.root].size == (int)m.size());
            ll y = (int)(rng() % 20) - 7;
            CHECK(t.countLess(y) == lower_bound(m.begin(), m.end(), y) - m.begin());
            if (!m.empty()) { int k = rng() % m.size(); t.root = t.kth(t.root, k); CHECK(t.a[t.root].val == m[k]); }
        }
        Splay s; vector<int> a; int root = 0;  // a holds node numbers
        for (int q = 0; q < 60; q++) {
            int n = a.size(), l = rng() % (n + 1), r = rng() % (n + 1), op = rng() % 5;
            if (l > r) swap(l, r);
            if (op <= 1) {
                int v = s.newNode((int)(rng() % 21) - 10);
                auto [x, y] = s.split(root, l);
                root = s.join(s.join(x, v), y); a.insert(a.begin() + l, v);
            } else if (op == 2) { root = s.reverseRange(root, l, r); reverse(a.begin() + l, a.begin() + r); }
            else if (op == 3) {
                auto [x, rest] = s.split(root, l); auto [mid, y] = s.split(rest, r - l);
                ll want = 0; for (int i = l; i < r; i++) want += s.a[a[i]].val;
                CHECK(s.a[mid].sum == want); root = s.join(s.join(x, mid), y);
            } else if (n) { int k = rng() % n; CHECK(s.positionOf(a[k]) == k); root = a[k]; }
            CHECK(s.a[root].size == (int)a.size() && s.a[root].parent == 0);
        }
        for (int k = 0; k < (int)a.size(); k++) { root = s.kth(root, k); CHECK(root == a[k]); }
    }
    {   // the comparison of zig-zig with plain rotations quoted in the chapter
        int n = 1000;
        for (int plain = 0; plain < 2; plain++) {
            Splay s; vector<int> id(n + 1);
            for (int i = 1; i <= n; i++) { id[i] = s.newNode(i); if (i > 1) { s.attach(id[i], id[i - 1], 0); s.pull(id[i]); } }
            ll rot = 0;
            for (int i = 1; i <= n; i++) {
                int x = id[i];
                for (int y = x; s.a[y].parent; y = s.a[y].parent) rot++;
                if (plain) while (s.a[x].parent) s.rotate(x);
                else s.splay(x);
            }
            cout << (plain ? "single rotations: " : "splay: ") << rot << "\n";
        }
        Splay s; vector<int> id(8);
        for (int i = 1; i <= 7; i++) { id[i] = s.newNode(i); if (i > 1) { s.attach(id[i], id[i - 1], 0); s.pull(id[i]); } }
        s.splay(1);
        function<void(int)> show = [&](int x) { if (!x) { cout << "."; return; } cout << "(" << s.a[x].val << " "; show(s.a[x].child[0]); cout << " "; show(s.a[x].child[1]); cout << ")"; };
        show(1); cout << "\n";
    }
    int n = 200000; auto start = clock();
    SplaySet t; for (int i = 0; i < n; i++) t.insert(i);
    for (int i = 0; i < n; i++) CHECK(t.countLess(i) == i);
    Splay s; int root = 0;
    for (int i = 0; i < n; i++) root = s.join(root, s.newNode(i));
    for (int q = 0; q < n; q++) { int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r); root = s.reverseRange(root, l, r); }
    CHECK(s.a[root].size == n && s.a[root].sum == (ll)n * (n - 1) / 2);
    cout << "big " << double(clock() - start) / CLOCKS_PER_SEC << "s\n";
}
