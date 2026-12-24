#include "bitmask-dp/tsp.hpp"
#include "bitmask-dp/assignment.hpp"
#include "bitmask-dp/job_order.hpp"
#include "bitmask-dp/partition.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

long long brutePartition(const vector<long long>& cost, int n, int i, vector<int>& g) {
    if (i == n) { long long s = 0; for (int m : g) s += cost[m]; return s; }
    long long b = LLONG_MAX;
    for (size_t k = 0; k < g.size(); k++) { g[k] |= 1 << i; b = min(b, brutePartition(cost, n, i + 1, g)); g[k] ^= 1 << i; }
    g.push_back(1 << i); b = min(b, brutePartition(cost, n, i + 1, g)); g.pop_back();
    return b;
}
int main() {
    mt19937 rng(9);
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 7 + 1;
        vector<vector<long long>> d(n, vector<long long>(n));
        for (auto& r : d) for (auto& x : r) x = it % 3 == 0 && rng() % 2 ? INF : (long long)(rng() % (it % 2 ? 5 : 1000000000));
        vector<int> p(n); iota(p.begin(), p.end(), 0);
        long long b = n == 1 ? 0 : LLONG_MAX;
        auto len = [&](const vector<int>& q) { long long s = 0; for (int i = 0; i < n; i++) s += d[q[i]][q[(i + 1) % n]]; return s; };
        if (n > 1) do b = min(b, len(p)); while (next_permutation(p.begin() + 1, p.end()));
        auto [total, tour] = shortestTour(d);
        CHECK(b >= INF ? total >= INF : total == b);
        if (b < INF) {
            CHECK((int)tour.size() == n && tour[0] == 0 && (n == 1 || len(tour) == b));
            sort(tour.begin(), tour.end());
            for (int i = 0; i < n; i++) CHECK(tour[i] == i);
        }
        int people = rng() % 6, jobs = people + rng() % 3;
        vector<vector<int>> c(people, vector<int>(jobs));
        for (auto& r : c) for (int& x : r) x = (int)(rng() % 21) - 5;
        vector<int> q(jobs); iota(q.begin(), q.end(), 0);
        long long a = LLONG_MAX;
        do { long long s = 0; for (int i = 0; i < people; i++) s += c[i][q[i]]; a = min(a, s); } while (next_permutation(q.begin(), q.end()));
        CHECK(cheapestAssignment(c) == a);

        n = rng() % 7;
        vector<int> t(n), e(n), w(n), o(n);
        for (int i = 0; i < n; i++) t[i] = rng() % 9, e[i] = rng() % 25, w[i] = rng() % 6, o[i] = i;
        long long j = LLONG_MAX;
        do { long long now = 0, s = 0; for (int i : o) now += t[i], s += w[i] * max(0LL, now - e[i]); j = min(j, s); } while (next_permutation(o.begin(), o.end()));
        CHECK(cheapestOrder(t, e, w) == j);

        n = rng() % 8;
        vector<long long> cost(1 << n);
        for (auto& x : cost) x = (long long)(rng() % 50) - (it % 2 ? 10 : 0);
        vector<int> g;
        auto [pc, groups] = cheapestPartition(cost);
        CHECK(pc == brutePartition(cost, n, 0, g));
        long long s = 0; int un = 0;
        for (int m : groups) { CHECK(m && !(un & m)); un |= m; s += cost[m]; }
        CHECK(s == pc && un == (1 << n) - 1);
    }
    // near contest limits
    vector<vector<long long>> d(20, vector<long long>(20));
    for (auto& r : d) for (auto& x : r) x = rng() % 1000000000;
    CHECK(shortestTour(d).second.size() == 20);
    vector<vector<int>> c(20, vector<int>(20, 1000000000));
    for (int i = 0; i < 20; i++) c[i][19 - i] = 999999999;
    CHECK(cheapestAssignment(c) == 20LL * 999999999);
    vector<int> t(20, 1000000), e(20, 0), w(20, 1000000);
    CHECK(cheapestOrder(t, e, w) == 210LL * 1000000000000);
    vector<long long> cost(1 << 17);
    for (int m = 0; m < 1 << 17; m++) cost[m] = __builtin_popcount(m) == 1 ? 1 : 100;
    CHECK(cheapestPartition(cost).first == 17);
    // the numbers printed in the chapter
    CHECK(shortestTour({{0, 4, 6, 5}, {4, 0, 3, 8}, {6, 3, 0, 2}, {5, 8, 2, 0}}).first == 14);
    CHECK(cheapestAssignment({{3, 2, 7}, {6, 3, 9}, {5, 8, 4}}) == 10);
    CHECK(cheapestPartition({0, 5, 5, 14, 5, 30, 9, 30}).first == 14);
    CHECK(cheapestOrder({3, 2, 4}, {3, 4, 6}, {1, 3, 2}) == 6);
}
