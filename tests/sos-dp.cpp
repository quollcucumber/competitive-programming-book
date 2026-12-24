#include "sos-dp/subset_sums.hpp"
#include "sos-dp/exact_union.hpp"
#include "sos-dp/two_best.hpp"
#include "sos-dp/near_masks.hpp"
#include "sos-dp/online_subset_sums.hpp"
#include "sos-dp/divisor_sums.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 6, N = 1 << n;
        vector<long long> a(N), sub(N, 0), sup(N, 0);
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        for (int S = 0; S < N; S++) for (int T = 0; T < N; T++) {
            if ((S & T) == T) sub[S] += a[T];
            if ((S & T) == S) sup[S] += a[T];
        }
        auto f = a;
        subsetSums(f); CHECK(f == sub); undoSubsetSums(f); CHECK(f == a);
        supersetSums(f); CHECK(f == sup); undoSupersetSums(f); CHECK(f == a);

        auto best = twoBestSubsets(a);
        for (int S = 0; S < N; S++) {
            vector<Entry> all;
            for (int T = 0; T < N; T++) if ((S & T) == T) all.push_back({a[T], T});
            sort(all.rbegin(), all.rend());
            CHECK(best[S][0] == all[0]);
            if (all.size() > 1) CHECK(best[S][1] == all[1]);
            else CHECK(best[S][1] == Entry(LLONG_MIN, -1));
        }
        auto near = sumsByDistance(a, n);
        for (int S = 0; S < N; S++) {
            vector<long long> want(n + 1, 0);
            for (int T = 0; T < N; T++) want[__builtin_popcount(S ^ T)] += a[T];
            CHECK(want == near[S]);
        }
        OnlineSubsetSums on(n);
        vector<long long> cur(N, 0);
        for (int q = 0; q < 30; q++) {
            int S = rng() % N;
            if (rng() % 2) { int d = (int)(rng() % 9) - 4; cur[S] += d; on.add(S, d); }
            else {
                long long want = 0;
                for (int T = 0; T < N; T++) if ((S & T) == T) want += cur[T];
                CHECK(want == on.query(S));
            }
        }
        int k = rng() % 8;
        n = rng() % 4; N = 1 << n;
        vector<int> sets(k);
        for (auto& s : sets) s = rng() % N;
        vector<long long> want(N, 0);
        for (int m = 0; m < 1 << k; m++) {
            int u = 0;
            for (int i = 0; i < k; i++) if (m >> i & 1) u |= sets[i];
            want[u]++;
        }
        CHECK(want == countByUnion(sets, n, 1000000007));
        for (auto& w : want) w %= 5;
        CHECK(want == countByUnion(sets, n, 5));

        int m = rng() % 40;
        vector<long long> d(m + 1, 0), e(m + 1, 0);
        for (int i = 1; i <= m; i++) d[i] = (int)(rng() % 21) - 10;
        for (int i = 1; i <= m; i++) for (int j = i; j <= m; j += i) e[j] += d[i];
        auto g = d;
        divisorSums(g); CHECK(g == e); undoDivisorSums(g); CHECK(g == d);
    }
    int n = 22;
    vector<long long> f(1 << n);
    for (auto& x : f) x = rng() % 1000;
    auto keep = f;
    subsetSums(f); undoSubsetSums(f); supersetSums(f); undoSupersetSums(f);
    CHECK(f == keep);
    f.resize(1 << 20);
    twoBestSubsets(f);
    f.resize(1 << 16);
    sumsByDistance(f, 16);
    vector<int> sets(1000000);
    for (auto& s : sets) s = rng() % (1 << 20);
    countByUnion(sets, 20, 1000000007);
    OnlineSubsetSums on(20);
    long long total = 0;
    for (int i = 0; i < 100000; i++) { on.add(rng() % (1 << 20), 1); total += on.query(rng() % (1 << 20)); }
    CHECK(total > 0);
    vector<long long> d(5000001, 1);
    divisorSums(d);
    CHECK(d[720720] == 240);
}
