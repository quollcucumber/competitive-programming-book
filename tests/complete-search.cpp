#include "complete-search/nested_loops.hpp"
#include "complete-search/subset_masks.hpp"
#include "complete-search/subset_pruned.hpp"
#include "complete-search/tours.hpp"
#include "complete-search/queens.hpp"
#include "complete-search/queens_bits.hpp"
#include "complete-search/addition_chain.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(3);
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

long long bruteQueens(int n) {  // all permutations, checking every pair
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long count = 0;
    do {
        bool ok = true;
        for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) ok &= abs(p[i] - p[j]) != i - j;
        count += ok;
    } while (next_permutation(p.begin(), p.end()));
    return count;
}

// Marks the shortest length of every number reachable with at most `left` more additions.
void allChains(vector<int>& c, int left, map<int, int>& shortest) {
    auto it = shortest.emplace(c.back(), (int)c.size() - 1).first;
    it->second = min(it->second, (int)c.size() - 1);
    if (!left) return;
    set<int> next;
    for (int x : c) for (int y : c) if (x + y > c.back()) next.insert(x + y);
    for (int x : next) { c.push_back(x); allChains(c, left - 1, shortest); c.pop_back(); }
}

int main() {
    for (int n = 0; n <= 150; n++) {
        long long ways = 0;
        for (int v = 0; v <= n; v++) for (int w = 0; v + w <= n; w++)
            ways += v % 3 == 0 && w % 5 == 0 && (n - v - w) % 7 == 0;
        CHECK(countThreeLoops(n) == ways && countTwoLoops(n) == ways);
    }

    for (int it = 0; it < 6000; it++) {
        int n = rng() % 11, top = 1 + rng() % 12;
        vector<long long> a(n);
        for (auto& x : a) x = rng() % top;
        long long target = (long long)(rng() % 40) - 2;
        map<long long, long long> ways = {{0, 1}};
        for (long long x : a) { auto w = ways; for (auto [s, c] : ways) w[s + x] += c; ways = w; }
        long long want = ways.count(target) ? ways[target] : 0;
        CHECK(countSubsetsByMask(a, target) == want);
        CHECK(countSubsetsPruned(a, target) == want);
    }

    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 7, top = it % 2 ? 4 : 1000;
        vector<vector<long long>> d(n, vector<long long>(n));
        for (auto& row : d) for (auto& x : row) x = rng() % top;
        vector<vector<long long>> best(1 << n, vector<long long>(n, 1e18));
        best[1][0] = 0;
        for (int m = 1; m < 1 << n; m++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (!(m >> j & 1)) best[m | 1 << j][j] = min(best[m | 1 << j][j], best[m][i] + d[i][j]);
        long long want = *min_element(best.back().begin(), best.back().end());
        CHECK(shortestTourPlain(d) == want);
        CHECK(shortestTourPruned(d) == want);
    }

    for (int n = 1; n <= 9; n++) {
        Queens q(n);
        q.place(0);
        long long want = bruteQueens(n);
        CHECK(q.solutions == want);
        CHECK(countQueens((1 << n) - 1, 0, 0, 0) == want);
    }

    map<int, int> shortest;
    vector<int> c = {1};
    allChains(c, 9, shortest);
    int tested = 0;
    for (int n = 1; n <= 140; n++) {
        auto chain = AdditionChain(n).solve();
        CHECK(chain[0] == 1 && chain.back() == n);
        for (size_t i = 1; i < chain.size(); i++) {
            bool ok = false;
            for (size_t x = 0; x < i; x++) for (size_t y = 0; y <= x; y++) ok |= chain[x] + chain[y] == chain[i];
            CHECK(ok && chain[i] > chain[i - 1]);
        }
        if (shortest.count(n)) {
            CHECK((int)chain.size() - 1 == shortest[n]);
            tested++;
        } else {
            CHECK(chain.size() - 1 > 9);
        }
    }
    CHECK(tested > 120);

    double t = now();
    auto lap = [&](const char* name) { cerr << name << " " << now() - t << "\n"; t = now(); };
    vector<long long> a(24);
    for (auto& x : a) x = rng() % 1000000 + 1;
    long long target = a[0] + a[5] + a[7] + a[20];
    long long slow = countSubsetsByMask(a, target); lap("mask 24");
    CHECK(countSubsetsPruned(a, target) == slow && slow >= 1); lap("pruned 24");
    vector<vector<long long>> d(11, vector<long long>(11));
    vector<pair<double, double>> p(11);
    for (auto& [x, y] : p) x = rng() % 1000, y = rng() % 1000;
    for (int i = 0; i < 11; i++) for (int j = 0; j < 11; j++) d[i][j] = llround(hypot(p[i].first - p[j].first, p[i].second - p[j].second));
    long long plain = shortestTourPlain(d); lap("tour 11 plain");
    CHECK(shortestTourPruned(d) == plain); lap("tour 11 pruned");
    Queens q(12); q.place(0); CHECK(q.solutions == 14200); lap("queens 12");
    CHECK(countQueens((1 << 12) - 1, 0, 0, 0) == 14200); lap("queens bits 12");
    CHECK(countQueens((1 << 14) - 1, 0, 0, 0) == 365596); lap("queens bits 14");
    CHECK(AdditionChain(1000).solve().size() == 13); lap("chain 1000");
}
