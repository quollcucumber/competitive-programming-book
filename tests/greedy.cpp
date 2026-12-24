#include "greedy/intervals.hpp"
#include "greedy/weighted_order.hpp"
#include "greedy/lateness.hpp"
#include "greedy/huffman.hpp"
#include "greedy/deadlines.hpp"
#include "greedy/non_adjacent.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

ll bruteMerge(vector<ll> p) {
    if (p.size() < 2) return 0;
    ll best = LLONG_MAX;
    for (size_t i = 0; i < p.size(); i++) for (size_t j = i + 1; j < p.size(); j++) {
        vector<ll> q;
        for (size_t k = 0; k < p.size(); k++) if (k != i && k != j) q.push_back(p[k]);
        q.push_back(p[i] + p[j]);
        best = min(best, p[i] + p[j] + bruteMerge(q));
    }
    return best;
}

int main() {
    mt19937 rng(3);
    auto R = [&](int lo, int hi) { return lo + (int)(rng() % (hi - lo + 1)); };
    for (int it = 0; it < 6000; it++) {
        int n = R(0, 9), V = R(2, 14);
        vector<pair<ll, ll>> iv(n);
        for (auto& [s, f] : iv) { s = R(-V, V); f = s + R(1, V); }
        size_t best = 0;
        for (int m = 0; m < 1 << n; m++) {
            bool ok = true;
            for (int i = 0; i < n; i++) for (int j = 0; j < i; j++)
                if (m >> i & m >> j & 1)
                    ok &= iv[i].second <= iv[j].first || iv[j].second <= iv[i].first;
            if (ok) best = max(best, (size_t)__builtin_popcount(m));
        }
        auto got = mostDisjoint(iv);
        CHECK(got.size() == best);
        for (size_t i = 1; i < got.size(); i++) CHECK(iv[got[i - 1]].second <= iv[got[i]].first);

        int m = R(0, 6);
        vector<Task> ts(m);
        vector<pair<ll, ll>> js(m);
        for (auto& t : ts) t = {R(1, V), R(1, V)};
        for (auto& [d, t] : js) d = R(0, 3 * V), t = R(1, V);
        vector<int> p(m);
        iota(p.begin(), p.end(), 0);
        ll bw = LLONG_MAX, bl = LLONG_MAX;
        do {
            ll c = 0, s = 0, c2 = 0, w = 0;
            for (int i : p) {
                c += ts[i].time, s += c * ts[i].weight;
                c2 += js[i].second, w = max(w, c2 - js[i].first);
            }
            bw = min(bw, s), bl = min(bl, w);
        } while (next_permutation(p.begin(), p.end()));
        CHECK(bw == minWeightedFinish(ts));
        CHECK(bl == minMaxLateness(js));

        if (it < 3000) {
            vector<ll> piles(R(0, 6));
            for (auto& x : piles) x = R(1, V);
            CHECK(bruteMerge(piles) == cheapestMerging(piles));
        }

        vector<pair<int, ll>> jobs(n);
        for (auto& [d, q] : jobs) d = R(1, max(1, V / 2)), q = R(0, V);
        ll bp = 0;
        for (int s = 0; s < 1 << n; s++) {
            vector<int> d;
            ll sum = 0;
            for (int i = 0; i < n; i++) if (s >> i & 1) d.push_back(jobs[i].first), sum += jobs[i].second;
            sort(d.begin(), d.end());
            bool ok = true;
            for (size_t i = 0; i < d.size(); i++) ok &= d[i] >= (int)i + 1;
            if (ok) bp = max(bp, sum);
        }
        CHECK(bp == bestProfit(jobs));

        vector<ll> a(n);
        for (auto& x : a) x = R(-V, V);
        for (int k = 0; k <= (n + 1) / 2; k++) {
            ll b = LLONG_MIN;
            for (int s = 0; s < 1 << n; s++) if (!(s & s >> 1) && __builtin_popcount(s) == k) {
                ll sum = 0;
                for (int i = 0; i < n; i++) if (s >> i & 1) sum += a[i];
                b = max(b, sum);
            }
            CHECK(b == bestNonAdjacent(a, k));
        }
    }
    CHECK(bestNonAdjacent({8, 9, 8, 1}, 2) == 16);
    int N = 200000;
    vector<pair<ll, ll>> iv(N);
    vector<Task> ts(N);
    vector<pair<int, ll>> jobs(N);
    vector<ll> a(N);
    for (int i = 0; i < N; i++) {
        iv[i].first = rng() % 1000000000; iv[i].second = iv[i].first + 1 + rng() % 100000;
        ts[i] = {R(1, 10000), R(1, 1000)};
        jobs[i] = {R(1, N), R(0, 1000000000)};
        a[i] = R(-1000000000, 1000000000);
    }
    mostDisjoint(iv); minWeightedFinish(ts); minMaxLateness(iv); bestProfit(jobs);
    CHECK(cheapestMerging(vector<ll>(1 << 17, 1)) == 17LL << 17);
    bestNonAdjacent(a, N / 2);
}
