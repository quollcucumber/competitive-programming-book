#include "tries/trie.hpp"
#include "tries/binary_trie.hpp"
#include "tries/persistent_trie.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int main() {
    for (int it = 0; it < 4000; it++) {
        Trie t;
        multiset<string> S;
        int k = 1 + rng() % 3;
        for (int op = 0; op < 25; op++) {
            string w = rnd(rng() % 5, k);
            if (rng() % 3 == 0 && S.count(w)) { t.erase(w); S.erase(S.find(w)); }
            else { t.insert(w); S.insert(w); }
            string q = rnd(rng() % 5, k);
            int c = 0;
            for (auto& x : S) c += x.compare(0, q.size(), q) == 0;
            CHECK(t.countWord(q) == (int)S.count(q) && t.countPrefix(q) == c);
        }
    }
    for (int it = 0; it < 6000; it++) {
        int V = it % 2 ? 8 : 1 << 30;
        auto val = [&]() { int x = rng() % V; return rng() % 9 ? x : V - 1; };
        BinaryTrie t;
        multiset<int> S;
        for (int op = 0; op < 20; op++) {
            if (S.size() > 1 && rng() % 3 == 0) {
                auto p = next(S.begin(), rng() % S.size());
                t.update(*p, -1);
                S.erase(p);
            } else { int x = val(); t.update(x, 1); S.insert(x); }
            int x = val(), best = 0, lim = op % 5 ? val() : V, c = 0;
            for (int y : S) best = max(best, x ^ y), c += (x ^ y) < lim;
            CHECK(t.maxXor(x) == best && t.countXorBelow(x, lim) == c);
        }
        int n = 1 + rng() % 8;
        vector<int> a(n);
        for (int& x : a) x = val();
        PersistentTrie p(a);
        for (int l = 0; l < n; l++) for (int r = l + 1; r <= n; r++) {
            int x = val(), best = 0;
            for (int i = l; i < r; i++) best = max(best, x ^ a[i]);
            CHECK(p.maxXor(l, r, x) == best);
        }
    }
    BinaryTrie ex;
    for (int x : {1, 4, 6}) ex.update(x, 1);
    CHECK(ex.maxXor(2) == 6);
    double t0 = now();
    int N = 200000;
    vector<int> a(N);
    for (int& x : a) x = rng() & ((1 << 30) - 1);
    BinaryTrie b;
    for (int x : a) b.update(x, 1);
    PersistentTrie p(a);
    int whole = 0, whole2 = 0;
    for (int x : a) {
        whole = max(whole, b.maxXor(x)), whole2 = max(whole2, p.maxXor(0, N, x));
        CHECK(b.countXorBelow(x, 1 << 30) == N);
    }
    CHECK(whole == whole2);
    Trie big;
    for (int i = 0; i < 10; i++) big.insert(rnd(100000, 26));
    CHECK(big.countPrefix("") == 10);
    CHECK(now() - t0 < 4);
}
