#define LOCAL
#include "stress-testing/check_pair.hpp"
#include "stress-testing/debug.hpp"
#include "stress-testing/find_failure.hpp"
#include "stress-testing/first_try.hpp"
#include "stress-testing/generators.hpp"
#include "stress-testing/max_product.hpp"
#include "stress-testing/shrink.hpp"

#define CHECK(c) do { if (!(c)) { cerr << "FAILED line " << __LINE__ << ": " #c "\n"; exit(1); } } while (0)

void show(const char* name, const vector<int>& a) {
    cout << name << ":";
    for (int x : a) cout << ' ' << x;
    cout << '\n';
}

int main() {
    // generators: ranges, all values reachable, permutations, tree shapes
    set<long long> seen;
    for (int i = 0; i < 5000; i++) {
        long long x = randomInt(-3, 4);
        CHECK(-3 <= x && x <= 4);
        seen.insert(x);
    }
    CHECK(seen.size() == 8);
    CHECK(randomInt(LLONG_MAX, LLONG_MAX) == LLONG_MAX && randomArray(0, 1, 2).empty());
    map<vector<int>, int> orders;
    for (int i = 0; i < 24000; i++) orders[randomPermutation(4)]++;
    CHECK(orders.size() == 24);
    for (auto& [p, times] : orders) CHECK(times > 800 && times < 1200);
    CHECK(randomPermutation(0).empty() && randomTree(1, 1).empty());
    for (int it = 0; it < 3000; it++) {
        int n = (int)randomInt(1, 12), reach = (int)randomInt(1, n);
        auto edges = randomTree(n, reach);
        CHECK((int)edges.size() == n - 1);
        vector<int> group(n), degree(n);
        iota(group.begin(), group.end(), 0);
        for (auto [u, v] : edges) {
            CHECK(0 <= u && u < n && 0 <= v && v < n && group[u] != group[v]);
            degree[u]++; degree[v]++;
            int from = group[u], to = group[v];
            for (int& g : group) if (g == from) g = to;
        }
        if (reach == 1) for (int d : degree) CHECK(d <= 2);
    }

    // the finished function against the brute force
    auto small = [](int n) { return randomArray(max(n, 2), -5, 5); };
    CHECK(!findFailure(small, maxProduct, maxProductBrute, 12, 3000));
    auto extreme = [](int n) {
        auto a = randomArray(max(n, 2), INT_MIN, INT_MAX);
        for (int& x : a) if (randomInt(0, 2) == 0) x = randomInt(0, 1) ? INT_MIN : INT_MAX;
        return a;
    };
    CHECK(!findFailure(extreme, maxProduct, maxProductBrute, 12, 3000));

    // the draft fails, and shrinking gives an input that cannot lose a number
    auto fails = [](const vector<int>& a) {
        return a.size() >= 2 && maxProductDraft(a) != maxProductBrute(a);
    };
    CHECK(maxProductDraft({3, 9, 4}) == 36);
    for (int it = 0; it < 2000; it++) {
        int low = randomInt(0, 1) ? -1000 : 1;
        vector<int> a = randomArray(8, low, low > 0 ? 6 : 1000);
        if (!fails(a)) continue;
        vector<int> b = shrink(a, fails);
        CHECK(fails(b));
        for (size_t i = 0; i < b.size(); i++) {
            auto c = b;
            c.erase(c.begin() + i);
            CHECK(!fails(c));
        }
    }
    rng.seed(1);
    auto failing = findFailure([](int n) { return randomArray(n + 1, 1, 9); },
                               maxProductDraft, maxProductBrute, 10, 100);
    CHECK(failing.has_value());
    show("first failure, positive", *failing);
    vector<int> shown{31, -58, 12, 77, -90, 45, 8};
    CHECK(fails(shown));
    show("shrunk", shrink(shown, fails));
    show("shrunk positive", shrink({4, 9, 2, 9, 7}, fails));

    // checker against direct search over all pairs
    for (int it = 0; it < 3000; it++) {
        auto a = randomArray((int)randomInt(2, 6), -3, 3);
        int n = a.size();
        long long best = maxProductBrute(a);
        bool found = false;
        for (int i = -1; i <= n; i++)
            for (int j = -1; j <= n; j++) {
                string verdict = checkPair(a, i, j, best);
                bool valid = 0 <= i && i < j && j < n;
                CHECK((verdict == "bad positions") == !valid);
                if (valid) CHECK((verdict == "ok") == (1LL * a[i] * a[j] == best));
                found |= verdict == "ok";
            }
        CHECK(found);
    }

    // debug output
    stringstream captured;
    auto old = cerr.rdbuf(captured.rdbuf());
    int width = 7;
    debug(width * 2);
    cerr.rdbuf(old);
    CHECK(captured.str().find(": width * 2 = 14\n") != string::npos);

    // how often does one random test find the two mistakes?
    for (auto [n, low, high] : vector<array<int, 3>>{
             {5, 1, 5}, {5, 1, 100}, {5, 1, 30000}, {100, 1, 30000}, {5, -100, 100}, {100, -100, 100}}) {
        int bad = 0;
        for (int it = 0; it < 200000; it++) bad += fails(randomArray(n, low, high));
        cout << "n=" << n << " " << low << ".." << high << " " << bad / 2000.0 << "%\n";
    }

    auto start = clock();
    auto big = randomArray(5000000, INT_MIN, INT_MAX);
    auto made = clock();
    CHECK(maxProduct(big) > 0);
    CHECK(double(clock() - made) / CLOCKS_PER_SEC < 0.5);
    CHECK((int)randomTree(1000000, 10).size() == 999999);
    cout << "speed " << double(made - start) / CLOCKS_PER_SEC << " " << double(clock() - made) / CLOCKS_PER_SEC << "\n";
}
