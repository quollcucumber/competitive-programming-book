#include "persistent-treap/persistent_treap.hpp"
#include "persistent-treap/persistent_lazy.hpp"
#include "persistent-treap/gnu_rope.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

template <class T> int depth(const T& p, int t) { return t ? 1 + max(depth(p, p.a[t].left), depth(p, p.a[t].right)) : 0; }
// Copies of the text keep the priority of their original: the bug described in the chapter.
struct FixedPriority {
    struct Node { int left, right, size; unsigned prio; }; vector<Node> a{{0, 0, 0, 0}};
    int make(int l, unsigned p, int r) { a.push_back({l, r, a[l].size + 1 + a[r].size, p}); return a.size() - 1; }
    int merge(int l, int r) {
        if (!l || !r) return l + r;
        Node x = a[l], y = a[r];
        if (x.prio >= y.prio) return make(x.left, x.prio, merge(x.right, r));
        return make(merge(l, y.left), y.prio, y.right);
    }
};
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 1500; it++) {
        PersistentText p; string s0(rng() % 8, 'a'); for (char& c : s0) c += rng() % 26;
        vector<int> root{p.build(s0)}; vector<string> text{s0};
        PersistentSequence q; vector<vector<ll>> arr; vector<int> qr;
        { vector<ll> v(rng() % 8); for (ll& x : v) x = rng() % 100; qr.push_back(q.build(v, 0, v.size())); arr.push_back(v); }
        for (int k = 0; k < 40; k++) {
            int v = rng() % root.size(), u = rng() % root.size(), n = text[v].size(), m = text[u].size();
            int l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            int x = rng() % (m + 1), y = rng() % (m + 1); if (x > y) swap(x, y);
            if (rng() % 2 && y - x < 60) {
                root.push_back(p.insert(root[v], l, p.substring(root[u], x, y)));
                text.push_back(text[v].substr(0, l) + text[u].substr(x, y - x) + text[v].substr(l));
            } else { root.push_back(p.erase(root[v], l, r)); text.push_back(text[v].substr(0, l) + text[v].substr(r)); }
            v = rng() % qr.size(); u = rng() % qr.size(); n = arr[v].size(); m = arr[u].size();
            l = rng() % (n + 1), r = rng() % (n + 1); if (l > r) swap(l, r);
            if (rng() % 3) { qr.push_back(q.reverse(qr[v], l, r)); arr.push_back(arr[v]); reverse(arr.back().begin() + l, arr.back().begin() + r); }
            else if (n + m < 200) { qr.push_back(q.merge(qr[v], qr[u])); arr.push_back(arr[v]); arr.back().insert(arr.back().end(), arr[u].begin(), arr[u].end()); }
            for (int t = 0; t < 5; t++) {
                int w = rng() % qr.size(), N = arr[w].size(), a = rng() % (N + 1), b = rng() % (N + 1); if (a > b) swap(a, b);
                CHECK(q.sum(qr[w], a, b) == accumulate(arr[w].begin() + a, arr[w].begin() + b, 0LL));
            }
        }
        for (size_t v = 0; v < root.size(); v++) {
            string out; p.write(root[v], out); CHECK(out == text[v]);
            for (size_t k = 0; k < out.size(); k++) CHECK(p.at(root[v], k) == out[k]);
        }
        for (size_t v = 0; v < qr.size(); v++) for (size_t k = 0; k < arr[v].size(); k++) CHECK(q.sum(qr[v], k, k + 1) == arr[v][k]);
    }
    for (int it = 0; it < 500; it++) {
        RopeHistory h; vector<string> text{""};
        for (int k = 0; k < 40; k++) {
            string s = text.back(); int n = s.size(), l = rng() % (n + 1);
            if (rng() % 3) { string add(1 + rng() % 5, 'a' + rng() % 26); h.insert(l, add); s.insert(l, add); }
            else { int len = rng() % (n - l + 1); h.erase(l, len); s.erase(l, len); }
            text.push_back(s);
        }
        for (size_t v = 0; v < text.size(); v++) {
            int n = text[v].size(), l = rng() % (n + 1), len = rng() % (n - l + 1);
            CHECK(h.read(v, 0, n) == text[v] && h.read(v, l, len) == text[v].substr(l, len));
        }
    }
    {
        auto begin = clock(); RopeHistory h; h.insert(0, string(200000, 'a'));
        for (int i = 0; i < 100000; i++) h.insert(rng() % 200000, "z");
        CHECK(h.version.back().size() == 300000 && h.version[1].size() == 200000);
        cout << "gnu rope " << double(clock() - begin) / CLOCKS_PER_SEC << "s\n";
    }
    for (int e : {8, 12, 16}) {
        FixedPriority f; int t = f.make(0, 12345, 0); for (int i = 0; i < e; i++) t = f.merge(t, t);
        int worst = 0; double avg = 0;
        for (int r = 0; r < 50; r++) { PersistentText p; int u = p.build("x"); for (int i = 0; i < e; i++) u = p.merge(u, u); int d = depth(p, u); worst = max(worst, d); avg += d / 50.0; }
        cout << "2^" << e << " fixed " << depth(f, t) << " sized avg " << avg << " worst " << worst << "\n";
        CHECK(depth(f, t) == 1 << e);
    }
    {   // random treap of 8 elements with frozen priorities, doubled
        FixedPriority f; int t = 0; for (int i = 0; i < 1000; i++) t = f.merge(t, f.make(0, rng(), 0));
        cout << "frozen 1000 start " << depth(f, t); for (int i = 0; i < 7; i++) t = f.merge(t, t); cout << " after 7 doublings " << depth(f, t) << "\n";
        double w = 0; for (int r = 0; r < 20; r++) { PersistentText p; string s(1000, 'a'); int u = p.build(s); for (int i = 0; i < 7; i++) u = p.merge(u, u); w += depth(p, u) / 20.0; } cout << "sized same " << w << "\n";
    }
    {   // doubling to 2^30
        double w = 0; int mx = 0; size_t nodes = 0;
        for (int r = 0; r < 200; r++) { PersistentText p; int u = p.build("x"); for (int i = 0; i < 30; i++) u = p.merge(u, u);
            // depth by DAG recursion with memo
            vector<int> memo(p.a.size(), 0); for (size_t i = 1; i < p.a.size(); i++) memo[i] = 1 + max(memo[p.a[i].left], memo[p.a[i].right]);
            w += memo[u] / 200.0; mx = max(mx, memo[u]); nodes = max(nodes, p.a.size()); }
        cout << "2^30 height avg " << w << " worst " << mx << " nodes " << nodes << "\n"; CHECK(mx < 200);
    }
    int n = 200000; auto start = clock();
    PersistentText p; string s(n, 'a'); for (char& c : s) c += rng() % 26; int t = p.build(s); size_t before = p.a.size();
    vector<int> versions{t}; double sum = 0; int worst = 0;
    for (int i = 0; i < 100000; i++) {  // copy a random piece elsewhere, cut back to n
        int l = rng() % n, r = min<int>(n, l + rng() % 1000), pos = rng() % n;
        t = p.insert(t, pos, p.substring(t, l, r)); t = p.split(t, n).first; versions.push_back(t);
        if (i % 1000 == 0) { int d = depth(p, t); worst = max(worst, d); sum += d / 100.0; }
    }
    cout << "edit nodes per op " << (p.a.size() - before) / 100000.0 << " bytes/node " << sizeof(p.a[0]) << " height avg " << sum << " worst " << worst << " time " << double(clock() - start) / CLOCKS_PER_SEC << "\n";
    CHECK(worst < 120);
    string out; p.write(versions[0], out); CHECK(out == s);
    {
        PersistentText e; int u = e.build(s); size_t b0 = e.a.size();
        for (int i = 0; i < 100000; i++) { int c = e.build("z"); u = e.insert(u, rng() % n, c); }
        cout << "single insert nodes per op " << (e.a.size() - b0) / 100000.0 << "\n";
    }
    PersistentSequence q; vector<ll> v(n, 1); int u = q.build(v, 0, n); ll x = 0; start = clock();
    for (int i = 0; i < 50000; i++) { int l = rng() % n, r = rng() % n; if (l > r) swap(l, r); u = q.reverse(u, l, r); x += q.sum(u, l, r) == r - l; }
    CHECK(x == 50000); cout << "lazy nodes/op " << (q.a.size() - n) / 50000.0 << " " << double(clock() - start) / CLOCKS_PER_SEC << "s\n";
}
