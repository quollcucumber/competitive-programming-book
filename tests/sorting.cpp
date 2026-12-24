#include "sorting/merge_sort.hpp"
#include "sorting/quick_sort.hpp"
#include "sorting/radix_sort.hpp"
#include "sorting/comparators.hpp"
#include "sorting/inversions.hpp"
#include "sorting/min_swaps.hpp"
#include "sorting/pair_differences.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// orders only by first, so the second component reveals instability
struct Item { int k, id; bool operator<(const Item& o) const { return k < o.k; } };

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 12, range = 1 + rng() % 12;
        vector<int> a(n);
        for (auto& x : a) x = (int)(rng() % range) - range / 2;
        if (it % 50 == 0) for (auto& x : a) x = rng() % 2 ? INT_MAX : INT_MIN;
        vector<int> want = a;                  // insertion sort as the reference
        for (int i = 1; i < n; i++)
            for (int j = i; j > 0 && want[j] < want[j - 1]; j--) swap(want[j], want[j - 1]);

        vector<Item> b(n), t(n);
        for (int i = 0; i < n; i++) b[i] = {a[i], i};
        mergeSort(b, t, 0, n);
        for (int i = 0; i < n; i++) {
            CHECK(b[i].k == want[i] && a[b[i].id] == b[i].k);
            if (i) CHECK(b[i - 1].k < b[i].k || b[i - 1].id < b[i].id);
        }
        auto q = a;
        quickSort(q, 0, n);
        CHECK(q == want);

        long long inv = 0;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) inv += a[i] > a[j];
        auto c = a;
        vector<int> tmp(n);
        CHECK(sortAndCount(c, tmp, 0, n) == inv && c == want);

        auto id = orderByValueDescending(a);
        CHECK((int)id.size() == n && (int)set<int>(id.begin(), id.end()).size() == n);
        for (int i = 1; i < n; i++)
            CHECK(a[id[i - 1]] > a[id[i]] || (a[id[i - 1]] == a[id[i]] && id[i - 1] < id[i]));

        vector<uint32_t> u(n);
        for (auto& x : u) x = rng() % 3 == 0 ? rng() : rng() % 4 << (rng() % 31);
        auto v = u;
        sort(v.begin(), v.end());
        radixSort(u);
        CHECK(u == v);
        vector<Item> ci(n);
        for (int i = 0; i < n; i++) ci[i] = {(int)(rng() % 4), i};
        auto cs = countingSort(ci, 4, [](const Item& x) { return x.k; });
        for (int i = 1; i < n; i++)
            CHECK(cs[i - 1].k < cs[i].k || (cs[i - 1].k == cs[i].k && cs[i - 1].id < cs[i].id));

        long long s = 0;
        vector<long long> w(n);
        for (auto& x : w) x = (int)(rng() % 41) - 20;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) s += llabs(w[i] - w[j]);
        CHECK(s == sumOfPairDifferences(w));

        Fraction x{(int)(rng() % 21) - 10, 1 + (int)(rng() % 9)}, y{(int)(rng() % 21) - 10, 1 + (int)(rng() % 9)};
        CHECK(smaller(x, y) == (x.p * 2520 / x.q < y.p * 2520 / y.q));
    }
    CHECK(smaller({LLONG_MAX - 1, LLONG_MAX}, {1, 1}) && !smaller({1, 1}, {1, 1}));

    // fewest swaps and fewest adjacent swaps, both by BFS over all permutations
    for (int n = 0; n <= 6; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        for (int adj = 0; adj < 2; adj++) {
            map<vector<int>, int> d{{p, 0}};
            queue<vector<int>> q;
            q.push(p);
            while (!q.empty()) {
                auto x = q.front(); q.pop();
                int dx = d[x];
                if (adj) {
                    auto y = x, t = x;
                    CHECK(sortAndCount(y, t, 0, n) == dx);
                } else CHECK(minSwapsToSort(x) == dx);
                for (int i = 0; i < n; i++) for (int j = i + 1; j < (adj ? min(n, i + 2) : n); j++) {
                    auto y = x;
                    swap(y[i], y[j]);
                    if (d.emplace(y, dx + 1).second) q.push(y);
                }
            }
        }
    }
    // the example from the chapter
    vector<int> e{5, 2, 7, 1, 6, 3, 8, 4}, et(8);
    CHECK(sortAndCount(e, et, 0, 8) == 12);
    CHECK(minSwapsToSort({2, 0, 1, 4, 3, 5}) == 3);

    int n = 1000000;
    auto timed = [&](const char* name, auto f) {
        auto t0 = chrono::steady_clock::now();
        f();
        double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << name << " " << s << "s\n";
        CHECK(s < 2);
    };
    vector<int> big(n), t(n);
    for (int kind = 0; kind < 3; kind++) {     // random, decreasing, few different values
        for (int i = 0; i < n; i++) big[i] = kind == 0 ? (int)(rng() >> 1) : kind == 1 ? n - i : rng() % 3;
        auto a = big, b = big, c = big;
        vector<uint32_t> u(big.begin(), big.end());
        long long inv = 0;
        timed("merge", [&] { mergeSort(a, t, 0, n); });
        timed("quick", [&] { quickSort(b, 0, n); });
        timed("inversions", [&] { inv = sortAndCount(c, t, 0, n); });
        timed("radix", [&] { radixSort(u); });
        sort(big.begin(), big.end());
        CHECK(a == big && b == big && c == big && equal(u.begin(), u.end(), big.begin(), [](uint32_t x, int y) { return (int)x == y; }));
        if (kind == 1) CHECK(inv == (long long)n * (n - 1) / 2);
    }
}
