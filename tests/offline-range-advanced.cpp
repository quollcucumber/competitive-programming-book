#include "offline-range-advanced/history_sum.hpp"
#include "offline-range-advanced/subarray_maxima.hpp"
#include "offline-range-advanced/zero_time.hpp"
#include "offline-range-advanced/historic_max.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
int main() {
    mt19937 rng(17);
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % 12; HistorySum H(n); ZeroTime Z(n); HistoricMax M(n); vector<ll> a(n), h(n), c(n), z(n), m(n), b(n);
        for (int q = 0; q < 50; q++) {
            int l = rng() % n, r = l + rng() % (n - l);
            switch (rng() % 3) {
            case 0: { ll x = (int)(rng() % 11) - 5; H.add(l, r, x); M.add(l, r, x); for (int i = l; i <= r; i++) a[i] += x, m[i] += x, b[i] = max(b[i], m[i]);
                int y = rng() % 2 ? 1 : -1; if (y < 0) { ll lo = *min_element(c.begin() + l, c.begin() + r + 1); if (lo == 0) y = 1; } Z.add(l, r, y); for (int i = l; i <= r; i++) c[i] += y; break; }
            case 1: H.tick(); Z.tick(); for (int i = 0; i < n; i++) h[i] += a[i], z[i] += c[i] == 0; break;
            default: { ll s = 0, t = 0, u = LLONG_MIN, w = LLONG_MIN; for (int i = l; i <= r; i++) s += h[i], t += z[i], u = max(u, m[i]), w = max(w, b[i]);
                CHECK(H.query(l, r) == s); CHECK(Z.zeros(l, r) == t); CHECK(M.query(l, r) == make_pair(u, w)); } }
        }
        vector<int> v(n); for (auto& x : v) x = (int)(rng() % (it % 2 ? 4 : 1000)) - (it % 4 == 0 ? 500 : 0); vector<pair<int,int>> qs; vector<ll> want;
        for (int l = 0; l < n; l++) for (int r = l; r < n; r++) { qs.push_back({l, r}); ll s = 0; for (int i = l; i <= r; i++) { int g = v[i]; for (int j = i; j <= r; j++) g = max(g, v[j]), s += g; } want.push_back(s); }
        CHECK(sumOfMaxima(v, qs) == want);
    }
    CHECK(sumOfMaxima({2, 1, 3}, {{0, 2}, {1, 2}})[0] == 14);
    CHECK(sumOfMaxima({}, {}).empty());
    int n = 200000; vector<int> v(n); for (auto& x : v) x = rng() % 1000000; vector<pair<int,int>> qs(n); for (auto& [l, r] : qs) { l = rng() % n; r = rng() % n; if (l > r) swap(l, r); }
    auto t = clock(); auto r1 = sumOfMaxima(v, qs); double e = double(clock() - t) / CLOCKS_PER_SEC; cerr << "hist " << e << "\n"; CHECK(e < 3);
    for (int k = 0; k < 3; k++) { auto [l, r] = qs[k]; ll s = 0; vector<ll> f(n); vector<int> st; ll cur = 0; for (int i = l; i <= r; i++) { while (!st.empty() && v[st.back()] <= v[i]) { int j = st.back(); st.pop_back(); cur -= (ll)v[j] * (j - (st.empty() ? l - 1 : st.back())); } cur += (ll)v[i] * (i - (st.empty() ? l - 1 : st.back())); st.push_back(i); s += cur; } CHECK(s == r1[k]); }
    t = clock(); ZeroTime Z(n); HistoricMax M(n); for (auto [l, r] : qs) { Z.add(l, r, 1); Z.tick(); M.add(l, r, 5); if (rng() % 2) Z.add(l, r, -1), M.add(l, r, -7); } e = double(clock() - t) / CLOCKS_PER_SEC; cerr << "zero+max " << e << "\n"; CHECK(e < 3);
}
