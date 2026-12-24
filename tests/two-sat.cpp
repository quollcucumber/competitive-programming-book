#include "two-sat/two_sat.hpp"
#include "two-sat/at_most_one.hpp"
#include "two-sat/smallest_solution.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

void tests() {
    mt19937 rng(1);
    int sat = 0, unsat = 0;
    for (int it = 0; it < 40000; it++) {
        int n = 1 + rng() % 6, m = rng() % (2 * n + 3);
        TwoSat ts(n);
        vector<pair<int, int>> cl;
        while (m--) {
            int p = rng() % (2 * n), q = rng() % (2 * n);
            cl.push_back({p, q});
            ts.either(p, q);
        }
        vector<int> group;
        if (rng() % 2) for (int k = rng() % 6; k--;) group.push_back(rng() % (2 * n));
        auto good = [&](auto val) {  // val(p): is literal p true?
            for (auto [p, q] : cl) if (!val(p) && !val(q)) return false;
            int c = 0;
            for (int p : group) c += val(p);
            return c <= 1;
        };
        int first = -1;  // lexicographically smallest, variable 0 most significant
        for (int s = 0; s < 1 << n && first < 0; s++)
            if (good([&](int p) { return ((s >> (n - 1 - p / 2) & 1) != 0) == (p % 2 == 0); })) first = s;
        if (rng() % 2 || !group.empty()) atMostOne(ts, group);
        bool ok = ts.solve();
        CHECK(ok == (first >= 0));
        (ok ? sat : unsat)++;
        if (ok) CHECK(good([&](int p) { return (ts.value[p / 2] != 0) == (p % 2 == 0); }));
        auto v = smallestSolution(ts);
        CHECK(ok == !v.empty());
        if (ok) for (int i = 0; i < n; i++) CHECK(v[i] == (first >> (n - 1 - i) & 1));
    }
    CHECK(sat > 5000 && unsat > 5000);
    CHECK(TwoSat(0).solve());
    {   // satisfiable by construction, 200000 variables and 400000 clauses
        int n = 200000;
        vector<char> x(n);
        for (auto& b : x) b = rng() % 2;
        TwoSat ts(n);
        vector<pair<int, int>> cl;
        while (cl.size() < 400000) {
            int p = rng() % (2 * n), q = rng() % (2 * n);
            if (x[p / 2] == (p % 2 == 0) || x[q / 2] == (q % 2 == 0)) cl.push_back({p, q}), ts.either(p, q);
        }
        CHECK(ts.solve());
        for (auto [p, q] : cl) CHECK(ts.value[p / 2] == (p % 2 == 0) || ts.value[q / 2] == (q % 2 == 0));
    }
    {   // one big group, one member forced
        int n = 200000;
        TwoSat ts(n);
        vector<int> all;
        for (int i = 0; i < n; i++) all.push_back(2 * i);
        atMostOne(ts, all);
        ts.either(2 * 777, 2 * 777);
        CHECK(ts.solve());
        for (int i = 0; i < n; i++) CHECK(ts.value[i] == (i == 777));
        ts.either(2 * 9999, 2 * 9999);
        CHECK(!ts.solve());
    }
    {   // the quadratic one at V = 5000
        int n = 5000;
        TwoSat ts(n);
        for (int i = 0; i + 1 < n; i++) ts.either(2 * i + 1, 2 * i + 2);  // x_i -> x_{i+1}
        ts.either(2 * 0, 2 * 0);
        auto v = smallestSolution(ts);
        CHECK(count(v.begin(), v.end(), 1) == n);
    }
}

int main() {  // deep recursion needs more than the default 8 MB stack
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 512u << 20);
    pthread_t th;
    CHECK(!pthread_create(&th, &attr, [](void*) -> void* { tests(); return nullptr; }, nullptr));
    pthread_join(th, nullptr);
}
