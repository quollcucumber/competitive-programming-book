#include "divide-and-conquer/tromino.hpp"
#include "divide-and-conquer/count_sums.hpp"
#include "divide-and-conquer/max_times_min.hpp"
#include "divide-and-conquer/closest_pair.hpp"
#include "divide-and-conquer/karatsuba.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

void checkTiling(int k, int hr, int hc) {
    Tromino t(k, hr, hc);
    int n = 1 << k;
    CHECK(t.used == (n * n - 1) / 3 && t.id[hr][hc] == 0);
    vector<vector<pair<int, int>>> cells(t.used + 1);
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) cells[t.id[i][j]].push_back({i, j});
    CHECK(cells[0].size() == 1);
    for (int x = 1; x <= t.used; x++) {
        CHECK(cells[x].size() == 3);
        int a = n, b = n, A = 0, B = 0;
        for (auto [i, j] : cells[x]) a = min(a, i), A = max(A, i), b = min(b, j), B = max(B, j);
        CHECK(A - a == 1 && B - b == 1);
    }
}

int main() {
    mt19937_64 rng(5);
    auto R = [&](ll lo, ll hi) { return lo + (ll)(rng() % (hi - lo + 1)); };
    for (int k = 0; k <= 4; k++)
        for (int i = 0; i < 1 << k; i++) for (int j = 0; j < 1 << k; j++) checkTiling(k, i, j);
    checkTiling(10, 777, 3);
    for (int it = 0; it < 20000; it++) {
        int n = R(0, 10), V = R(1, 9);
        ll K = R(-2 * V, 2 * V), cnt = 0, mm = 0;
        bool huge = it % 5 == 0;
        vector<ll> a(n), b(n);
        for (auto& x : a) x = R(-V, V);
        for (auto& x : b) x = huge ? MOD - 1 - R(0, V) : R(0, V);
        for (int l = 0; l < n; l++) {
            ll s = 0, mx = 0, mn = LLONG_MAX;
            for (int r = l; r < n; r++) {
                s += a[r], cnt += s <= K, mx = max(mx, b[r]), mn = min(mn, b[r]);
                mm = (mm + mx * mn) % MOD;
            }
        }
        CHECK(cnt == subarraysWithSumAtMost(a, K));
        CHECK(mm == sumMaxMin(b, 0, n));
        int m = R(2, 14);
        ll W = it % 7 ? R(1, 12) : 1000000000;
        vector<Point> p(m);
        for (auto& q : p) q = {R(-W, W), R(-W, W)};
        if (it % 3 == 0) for (auto& q : p) q.first = 0;
        ll d = LLONG_MAX;
        for (int i = 0; i < m; i++) for (int j = 0; j < i; j++) d = min(d, dist2(p[i], p[j]));
        CHECK(d == closestPair(p));
    }
    CHECK(closestPair({{-1000000000, -1000000000}, {1000000000, 1000000000}}) == 8000000000000000000LL);
    CHECK(closestPair({{0,1},{1,5},{2,3},{4,2},{5,3},{7,0},{8,4},{9,2}}) == 2);
    CHECK(sumMaxMin({3, 1, 2, 4}, 0, 4) == 54);
    CHECK(subarraysWithSumAtMost({2, -1, 3}, 2) == 4);
    for (int it = 0; it < 3000; it++) {
        Poly a(R(1, it % 10 ? 40 : 300)), b(R(1, it % 10 ? 40 : 300));
        for (auto& x : a) x = it % 2 ? KMOD - 1 : R(0, KMOD - 1);
        for (auto& x : b) x = it % 2 ? KMOD - 1 : R(0, KMOD - 1);
        Poly c(a.size() + b.size() - 1);
        for (size_t i = 0; i < a.size(); i++) for (size_t j = 0; j < b.size(); j++)
            c[i + j] = (c[i + j] + a[i] * b[j]) % KMOD;
        CHECK(c == multiply(a, b));
    }
    auto T = [&](const char* s) {
        static auto t0 = chrono::steady_clock::now();
        auto t = chrono::steady_clock::now();
        cerr << s << " " << chrono::duration<double>(t - t0).count() << "\n", t0 = t;
    };
    T("start");
    int N = 500000;
    vector<ll> a(N);
    for (auto& x : a) x = R(0, 900000000);
    sumMaxMin(a, 0, N); T("maxmin");
    subarraysWithSumAtMost(a, 1000000000000); T("sums");
    vector<Point> p(N);
    for (auto& q : p) q = {R(-1000000000, 1000000000), R(-1000000000, 1000000000)};
    closestPair(p);
    for (auto& q : p) q.first = 7;
    closestPair(p); T("closest");
    Poly x(1 << 16), y(1 << 16);
    for (auto& v : x) v = R(0, KMOD - 1);
    for (auto& v : y) v = R(0, KMOD - 1);
    multiply(x, y); T("karatsuba 65536");
}
