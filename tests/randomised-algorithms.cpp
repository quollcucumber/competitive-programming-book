#include "randomised-algorithms/shuffle.hpp"
#include "randomised-algorithms/popular_line.hpp"
#include "randomised-algorithms/random_order_min.hpp"
#include "randomised-algorithms/colour_coding.hpp"
#include "randomised-algorithms/multiset_hash.hpp"
#include "randomised-algorithms/freivalds.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

long long brutePath(int n, const vector<vector<long long>>& w, int k) {
    long long best = -1;
    vector<char> used(n, 0);
    auto go = [&](auto&& self, int v, int left, long long sum) -> void {
        if (!left) { best = max(best, sum); return; }
        used[v] = 1;
        for (int u = 0; u < n; u++) if (!used[u] && w[v][u] >= 0) self(self, u, left - 1, sum + w[v][u]);
        used[v] = 0;
    };
    for (int v = 0; v < n; v++) go(go, v, k - 1, 0);
    return best;
}

int main() {
    // every order of 4 elements must be about equally common (sd is about 100 here)
    map<vector<int>, int> seen;
    for (int it = 0; it < 240000; it++) {
        vector<int> a{0, 1, 2, 3};
        randomShuffle(a);
        seen[a]++;
    }
    CHECK(seen.size() == 24);
    for (auto& [a, c] : seen) CHECK(abs(c - 10000) < 800);
    { vector<int> e, one{7}; randomShuffle(e); randomShuffle(one); CHECK(e.empty() && one[0] == 7); }

    for (int it = 0; it < 3000; it++) {
        int n = randomInt(2, 9), big = it % 5 == 0 ? 1000000000 : 1;
        set<pair<long long, long long>> s;
        while ((int)s.size() < n) s.insert({randomInt(-2, 2) * big, randomInt(-2, 2) * big});
        vector<pair<long long, long long>> p(s.begin(), s.end());
        int best = 0;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) {
            int c = 0;
            for (auto [x, y] : p)
                c += (__int128)(p[j].first - p[i].first) * (y - p[i].second) == (__int128)(p[j].second - p[i].second) * (x - p[i].first);
            best = max(best, c);
        }
        CHECK(popularLine(p, 1000) == best);
    }
    {   // a line with a third of 200000 points
        vector<pair<long long, long long>> p;
        for (int i = 0; i < 200000; i++)
            if (i % 3) p.push_back({randomInt(-1e9, 1e9), randomInt(-1e9, 1e9)});
            else p.push_back({i, 3LL * i + 1});
        double t = now();
        CHECK(popularLine(p, 200) >= 66667);
        cerr << "line " << now() - t << "\n";
    }

    long long calls = 0;
    for (int it = 0; it < 5000; it++) {
        int n = it < 4000 ? randomInt(1, 8) : 1000;
        vector<long long> v(n);
        for (int i = 0; i < n; i++) v[i] = it < 4000 ? randomInt(-3, 3) : n - i;
        long long r = minInRandomOrder(n, [&](int i) { calls += it >= 4000; return v[i]; },
                                       [&](int i, long long b) { return v[i] < b; });
        CHECK(r == *min_element(v.begin(), v.end()));
    }
    CHECK(calls > 7000 && calls < 8000);  // harmonic number of 1000 is 7.485, times 1000 runs

    {
        vector<Edge> e{{0, 1, 4}, {1, 2, 3}, {2, 3, 6}, {3, 4, 2}, {1, 3, 5}};
        CHECK(heaviestPath(5, e, 3, 200) == 11);
    }
    for (int it = 0; it < 3000; it++) {
        int n = randomInt(1, 7), k = randomInt(1, 4);
        vector<vector<long long>> w(n, vector<long long>(n, -1));
        vector<Edge> e;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (randomInt(0, 2) == 0) {
            w[i][j] = w[j][i] = randomInt(0, 9);
            e.push_back({i, j, w[i][j]});
        }
        CHECK(heaviestPath(n, e, k, 400) == brutePath(n, w, k));
    }
    {
        int n = 2000;
        vector<Edge> e;
        for (int i = 0; i < 5000; i++) { int u = randomInt(0, n - 1), v = randomInt(0, n - 1); if (u != v) e.push_back({u, v, 1}); }
        double t = now();
        CHECK(heaviestPath(n, e, 6, 500) == 5);
        cerr << "colour coding " << now() - t << "\n";
    }

    for (int it = 0; it < 5000; it++) {
        int n = randomInt(0, 10);
        vector<int> a(n);
        for (int& x : a) x = it % 9 ? randomInt(0, 2) : (randomInt(0, 1) ? INT_MAX : INT_MIN);
        MultisetHash h(a);
        for (int q = 0; q < 20; q++) {
            int l1 = randomInt(0, n), r1 = randomInt(l1, n), l2 = randomInt(0, n), r2 = randomInt(l2, n);
            vector<int> x(a.begin() + l1, a.begin() + r1), y(a.begin() + l2, a.begin() + r2);
            sort(x.begin(), x.end()); sort(y.begin(), y.end());
            CHECK(h.same(l1, r1, l2, r2) == (x == y));
        }
    }
    {
        vector<int> a(1000000);
        for (int& x : a) x = randomInt(0, 1e9);
        double t = now();
        MultisetHash h(a);
        CHECK(!h.same(0, 500000, 500000, 1000000));
        cerr << "hash " << now() - t << "\n";
    }

    for (int it = 0; it < 5000; it++) {
        int n = randomInt(0, 5);
        Matrix a(n, vector<long long>(n)), b = a, c = a;
        auto val = [&] { return it % 7 ? randomInt(0, 3) : P - 1 - randomInt(0, 1); };
        for (auto* m : {&a, &b}) for (auto& r : *m) for (auto& x : r) x = val();
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++)
            c[i][j] = (c[i][j] + (__int128)a[i][k] * b[k][j]) % P;
        CHECK(productIs(a, b, c));
        if (n) {
            auto& x = c[randomInt(0, n - 1)][randomInt(0, n - 1)];
            x = (x + 1) % P;
            CHECK(!productIs(a, b, c));
        }
    }
    {
        int n = 1000;
        Matrix a(n, vector<long long>(n, 0)), b = a, c = a;
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        randomShuffle(p);
        for (int i = 0; i < n; i++) a[i][p[i]] = 1;  // a permutes the rows of b
        for (auto& r : b) for (auto& x : r) x = randomInt(0, P - 1);
        for (int i = 0; i < n; i++) c[i] = b[p[i]];
        double t = now();
        CHECK(productIs(a, b, c));
        cerr << "freivalds " << now() - t << "\n";
        c[500][500] ^= 1;
        CHECK(!productIs(a, b, c));
    }
}
