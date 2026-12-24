#include "van-emde-boas/veb.hpp"
#include "van-emde-boas/word_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;

template <class T> void compare(T& t, int u, mt19937& rng, int steps) {
    set<int> s; for (int q = 0; q < steps; q++) {
        int x = rng() % u; if (rng() % 9 < 5) { t.insert(x); s.insert(x); } else { t.erase(x); s.erase(x); }
        int from = u <= 300 ? 0 : -8, to = u <= 300 ? u : 8;
        for (int i = from; i < to; i++) {
            int y = i >= 0 && u <= 300 ? i : i == 0 ? 0 : i == 1 ? u - 1 : i == 2 ? x : (int)(rng() % u);
            auto a = s.upper_bound(y), b = s.lower_bound(y);
            CHECK(t.contains(y) == (s.count(y) > 0));
            CHECK(t.next(y) == (a == s.end() ? -1 : *a));
            CHECK(t.prev(y) == (b == s.begin() ? -1 : *prev(b)));
        }
    }
    for (int x = 0; x < min(u, 300); x++) t.erase(x);
    if (u <= 300) for (int y = 0; y < u; y++) CHECK(t.next(y) == -1 && t.prev(y) == -1);
}
template <class T, class F> double bench(T& t, int u, int n, F name) {
    mt19937 rng(5); auto start = clock(); unsigned x = 0;
    for (int i = 0; i < n; i++) t.insert(rng() % u);
    for (int i = 0; i < 3 * n; i++) { int y = rng() % u; x += t.next(y); x += t.prev(y); if (i % 3 == 0) { t.erase(rng() % u); t.insert(y); } }
    double sec = double(clock() - start) / CLOCKS_PER_SEC; cout << name << " " << sec << "s check " << x << "\n"; return x;
}
struct StdSet { set<int> s; void insert(int x) { s.insert(x); } void erase(int x) { s.erase(x); }
    int next(int x) { auto i = s.upper_bound(x); return i == s.end() ? -1 : *i; } int prev(int x) { auto i = s.lower_bound(x); return i == s.begin() ? -1 : *std::prev(i); } };
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 60; it++) {
        { auto t = make_unique<Veb<3>>(); compare(*t, 8, rng, 100); }
        { auto t = make_unique<Veb<7>>(); compare(*t, 128, rng, 300); }
        { auto t = make_unique<Veb<8>>(); compare(*t, 256, rng, 300); }
        { auto t = make_unique<Veb<13>>(); compare(*t, 1 << 13, rng, 1000); }
        for (int n : {1, 2, 63, 64, 65, 128, 129, 300}) { WordTree w(n); compare(w, n, rng, 200); CHECK(w.first() == -1); w.insert(n - 1); CHECK(w.first() == n - 1); }
        for (int n : {4095, 4096, 4097, 5000}) { WordTree w(n); compare(w, n, rng, 1000); }
    }
    { auto t = make_unique<Veb<14>>(); compare(*t, 1 << 14, rng, 200000); WordTree w(300000); compare(w, 300000, rng, 200000); }
    cout << "bytes " << sizeof(Veb<20>) << " " << sizeof(Veb<24>) << "\n";
    int u = 1 << 24, n = 1000000; auto v = make_unique<Veb<24>>(); WordTree w(u); StdSet s;
    double a = bench(*v, u, n, "veb"), b = bench(w, u, n, "word"), c = bench(s, u, n, "set"); CHECK(a == b && b == c);
}
