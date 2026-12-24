#include "monotonic-stack-queue/next_greater.hpp"
#include "monotonic-stack-queue/sum_minima.hpp"
#include "monotonic-stack-queue/histogram.hpp"
#include "monotonic-stack-queue/empty_rectangle.hpp"
#include "monotonic-stack-queue/mono_queue.hpp"
#include "monotonic-stack-queue/bounded_spread.hpp"
#include "monotonic-stack-queue/shortest_sum.hpp"
#include "monotonic-stack-queue/offline_min.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

int main() {
    mt19937 rng(5);
    auto R = [&](int lo, int hi) { return lo + (int)(rng() % (hi - lo + 1)); };
    for (int it = 0; it < 20000; it++) {
        int n = R(0, 9), V = R(1, 9);
        vector<ll> a(n), h(n);
        for (auto& x : a) x = R(-V, V);
        for (auto& x : h) x = R(0, V);
        auto ng = nextGreater(a);
        for (int i = 0; i < n; i++) {
            int j = i + 1;
            while (j < n && a[j] <= a[i]) j++;
            CHECK(ng[i] == j);
        }
        ll sum = 0, area = 0, need = R(1, 2 * V), d = R(0, V);
        int spread = 0, shortest = -1;
        vector<pair<int, int>> qs;
        vector<ll> mins;
        for (int l = 0; l < n; l++) {
            ll mn = LLONG_MAX, mx = LLONG_MIN, s = 0, mh = LLONG_MAX;
            for (int r = l; r < n; r++) {
                mn = min(mn, a[r]), mx = max(mx, a[r]), s += a[r], mh = min(mh, h[r]);
                sum += mn, area = max(area, mh * (r - l + 1));
                if (mx - mn <= d) spread = max(spread, r - l + 1);
                if (s >= need && (shortest == -1 || r - l + 1 < shortest)) shortest = r - l + 1;
                qs.push_back({l, r}), mins.push_back(mn);
            }
        }
        CHECK(sum == sumOfMinima(a));
        CHECK(area == largestRectangle(h));
        CHECK(spread == longestBoundedSpread(a, d));
        CHECK(shortest == shortestWithSum(a, need));
        CHECK(mins == offlineMinima(a, qs));
        for (int k = 1; k <= n; k++) {
            auto w = windowMinima(a, k);
            CHECK((int)w.size() == n - k + 1);
            for (int l = 0; l + k <= n; l++) CHECK(w[l] == *min_element(a.begin() + l, a.begin() + l + k));
        }
        int H = R(0, 5), W = R(1, 5);
        vector<string> g(H, string(W, '.'));
        for (auto& row : g) for (auto& c : row) if (R(0, 3) == 0) c = '#';
        ll be = 0;
        for (int x = 0; x < H; x++) for (int y = 0; y < W; y++)
            for (int X = x; X < H; X++) for (int Y = y; Y < W; Y++) {
                bool ok = true;
                for (int i = x; i <= X; i++) for (int j = y; j <= Y; j++) ok &= g[i][j] == '.';
                if (ok) be = max(be, ll(X - x + 1) * (Y - y + 1));
            }
        CHECK(be == largestEmptyRectangle(g));
    }
    CHECK(sumOfMinima({3, 1, 2, 1}) == 13);
    CHECK(largestRectangle({2, 1, 4, 5, 3, 2}) == 9);
    CHECK((windowMinima({4, 2, 5, 3, 6, 1}, 3) == vector<ll>{2, 2, 3, 1}));
    CHECK(shortestWithSum({4, -3, 3, 5}, 7) == 2);
    int N = 1000000;
    vector<ll> up(N), a(N);
    for (int i = 0; i < N; i++) up[i] = i, a[i] = R(0, 1000000);
    CHECK(largestRectangle(up) == 250000000000LL);
    vector<pair<int, int>> qs(N);
    for (auto& [l, r] : qs) { l = R(0, N - 1), r = R(0, N - 1); if (l > r) swap(l, r); }
    nextGreater(a); sumOfMinima(a); windowMinima(a, 1000); longestBoundedSpread(a, 900000);
    shortestWithSum(a, 1000000000); offlineMinima(a, qs);
    largestEmptyRectangle(vector<string>(2000, string(2000, '.')));
}
