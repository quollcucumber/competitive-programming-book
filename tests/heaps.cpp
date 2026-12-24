#include "heaps/binary_heap.hpp"
#include "heaps/erasable_heap.hpp"
#include "heaps/running_median.hpp"
#include "heaps/kway_merge.hpp"
#include "heaps/leftist_heap.hpp"
#include "heaps/pairing_heap.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

template <class H>
void testMeldable(mt19937& rng) {
    H h;
    int k = 1 + rng() % 5;
    vector<int> root(k, 0);
    vector<multiset<long long>> ref(k);
    for (int q = 0; q < 80; q++) {
        int i = rng() % k, j = rng() % k, t = rng() % 5;
        if (t < 3) {
            long long x = (int)(rng() % 21) - 10;
            root[i] = h.merge(root[i], h.make(x));
            ref[i].insert(x);
        } else if (t == 3 && !ref[i].empty()) {
            root[i] = h.pop(root[i]);
            ref[i].erase(ref[i].begin());
        } else if (t == 4 && i != j) {
            root[i] = h.merge(root[i], root[j]);
            root[j] = 0;
            ref[i].insert(ref[j].begin(), ref[j].end());
            ref[j].clear();
        }
        for (int a = 0; a < k; a++) {
            CHECK((root[a] == 0) == ref[a].empty());
            if (root[a]) CHECK(h.top(root[a]) == *ref[a].begin());
        }
    }
    for (int a = 0; a < k; a++) while (root[a]) {
        CHECK(h.top(root[a]) == *ref[a].begin());
        root[a] = h.pop(root[a]); ref[a].erase(ref[a].begin());
        CHECK((root[a] == 0) == ref[a].empty());
    }
}
template <class H>
void bigMeldable() {
    const int N = 300000;
    H h;
    vector<int> r(N);
    for (int i = 0; i < N; i++) r[i] = h.make((i * 7919LL) % N);
    for (int len = 1; len < N; len *= 2) for (int i = 0; i + len < N; i += 2 * len) r[i] = h.merge(r[i], r[i + len]);
    for (int i = 0; i < N; i++) { CHECK(h.top(r[0]) == i); r[0] = h.pop(r[0]); }
    int s = 0;  // sorted insertions, both directions
    for (int i = 0; i < N; i++) s = h.merge(s, h.make(i));
    for (int i = N; i--;) s = h.merge(s, h.make(i));
    for (int i = 0; i < 2 * N; i++) { CHECK(h.top(s) == i / 2); s = h.pop(s); }
    CHECK(s == 0);
}

int main() {
    mt19937 rng(7);
    auto rnd = [&](int n) { return (int)(rng() % n); };
    for (int it = 0; it < 5000; it++) {
        vector<int> init(rnd(12));
        for (int& x : init) x = rnd(15) - 7;
        MinHeap<int> h(init);
        ErasableHeap<int> e;
        for (int x : init) e.push(x);
        multiset<int> a(init.begin(), init.end()), b = a;
        RunningMedian m;
        vector<int> seen;
        for (int q = 0; q < 40; q++) {
            int x = rnd(15) - 7;
            if (rnd(2)) { h.push(x); a.insert(x); } else if (!a.empty()) { h.pop(); a.erase(a.begin()); }
            CHECK(h.empty() == a.empty());
            if (!a.empty()) CHECK(h.top() == *a.begin());
            int t = rnd(3);
            if (t == 0) { e.push(x); b.insert(x); }
            else if (!b.empty() && t == 1) { auto p = next(b.begin(), rnd(b.size())); e.erase(*p); b.erase(p); }
            else if (!b.empty()) { e.pop(); b.erase(b.begin()); }
            CHECK(e.size() == (int)b.size());
            if (!b.empty() && rnd(2)) CHECK(e.top() == *b.begin());
            m.insert(x); seen.push_back(x); sort(seen.begin(), seen.end());
            CHECK(m.median() == seen[(seen.size() - 1) / 2]);
        }
        vector<vector<int>> l(rnd(5));
        vector<int> all;
        for (auto& v : l) { v.resize(rnd(6)); for (int& x : v) { x = rnd(9); all.push_back(x); } sort(v.begin(), v.end()); }
        sort(all.begin(), all.end());
        CHECK(mergeSorted(l) == all);
        testMeldable<LeftistHeaps>(rng);
        testMeldable<PairingHeaps>(rng);
    }
    // leftist invariants: right spine is short
    LeftistHeaps lh;
    int r = 0;
    for (int i = 0; i < 100000; i++) {
        r = lh.push(r, rng());
        int len = 0;
        for (int x = r; x; x = lh.t[x].right) len++;
        CHECK((1LL << len) - 1 <= i + 1);
    }
    const int N = 1000000;
    vector<int> v(N);
    for (int& x : v) x = rng();
    MinHeap<int> h(v);
    RunningMedian m;
    for (int x : v) m.insert(x);
    sort(v.begin(), v.end());
    CHECK(m.median() == v[(N - 1) / 2]);
    for (int x : v) { CHECK(h.top() == x); h.pop(); }
    bigMeldable<LeftistHeaps>();
    bigMeldable<PairingHeaps>();
}
