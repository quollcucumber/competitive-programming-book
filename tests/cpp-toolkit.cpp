#include "cpp-toolkit/fast_input.hpp"
#include "cpp-toolkit/int_math.hpp"
#include "cpp-toolkit/nearest_previous.hpp"
#include "cpp-toolkit/ordering.hpp"
#include "cpp-toolkit/recursive_lambda.hpp"
#include "cpp-toolkit/template.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

mt19937_64 rng(1);
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

template <class T> void testReader(int n) {
    FILE* f = tmpfile();
    vector<T> want;
    for (int i = 0; i < n; i++) {
        T x = rng();
        if (i % 7 == 0) x = numeric_limits<T>::min();
        if (i % 7 == 1) x = numeric_limits<T>::max();
        if (i % 7 == 2) x = 0;
        if (i % 7 == 3) x = (int)(rng() % 21) - 10;
        want.push_back(x);
        fprintf(f, "%lld%s", (long long)x, i + 1 == n && n % 2 ? "" : i % 5 ? " " : " \r\n  ");
    }
    rewind(f);
    FastInput in(f);
    T x;
    for (T w : want) CHECK(in.read(x) && x == w);
    CHECK(!in.read(x) && !in.read(x));
    fclose(f);
}

int main() {
    // The first call replaces the stream buffers, so it must come before the redirection below.
    ios::sync_with_stdio(false);
    for (int it = 0; it < 3000; it++) testReader<int>(it % 40), testReader<long long>(it % 40);
    testReader<int>(300000);
    testReader<long long>(300000);

    for (int a = -200; a <= 200; a++) for (int b = 1; b <= 30; b++) {
        CHECK(floorDiv(a, b) == floor((double)a / b));
        CHECK(ceilDiv(a, b) == ceil((double)a / b));
    }
    CHECK(floorDiv(LLONG_MIN, 1) == LLONG_MIN && ceilDiv(LLONG_MIN + 1, 2) == -LLONG_MAX / 2);
    for (int a = 0; a <= 40; a++) for (int b = 0; b <= 40; b++) for (int c = 0; c < 60; c++)
        CHECK(mulCapped(a, b, c * 30) == min(a * b, c * 30));
    CHECK(mulCapped(LLONG_MAX, LLONG_MAX, LLONG_MAX) == LLONG_MAX);
    CHECK(mulCapped(3037000500LL, 3037000499LL, LLONG_MAX) == 3037000500LL * 3037000499LL);
    for (long long x = 0, r = 0; x < 200000; x++) {
        if ((r + 1) * (r + 1) <= x) r++;
        CHECK(intSqrt(x) == r);
    }
    for (int it = 0; it < 300000; it++) {
        long long r = rng() % 2000000001;
        if (it == 0) r = 2000000000;
        if (r) CHECK(intSqrt(r * r - 1) == r - 1);
        CHECK(intSqrt(r * r) == r);
        if (r < 2000000000) CHECK(intSqrt(r * r + 2 * r) == r);
    }

    for (int it = 0; it < 10000; it++) {
        int n = rng() % 9;
        vector<long long> a(n);
        for (auto& x : a) x = (int)(rng() % 31) - 15;
        auto got = nearestPrevious(a);
        CHECK((int)got.size() == n);
        for (int i = 0; i < n; i++) {
            long long best = -1;
            for (int j = 0; j < i; j++) if (best == -1 || abs(a[i] - a[j]) < best) best = abs(a[i] - a[j]);
            CHECK(got[i] == best);
        }

        vector<Job> jobs(n);
        for (auto& j : jobs) j = {(int)(rng() % 3), (long long)(rng() % 3)};
        auto order = jobOrder(jobs);
        vector<array<long long, 3>> want;
        for (int i = 0; i < n; i++) want.push_back({jobs[i].deadline, -jobs[i].reward, i});
        sort(want.begin(), want.end());
        CHECK((int)order.size() == n);
        for (int i = 0; i < n; i++) CHECK(order[i] == want[i][2]);

        vector<long long> piles(n);
        for (auto& x : piles) x = rng() % 10;
        vector<long long> p = piles;
        long long cost = 0;
        while (p.size() > 1) {
            sort(p.rbegin(), p.rend());
            long long s = p.back(); p.pop_back();
            s += p.back(); p.back() = s;
            cost += s;
        }
        CHECK(mergeCost(piles) == cost);

        int m = 1 + rng() % 9;
        vector<int> name(m), par(m, -1), sz(m, 0);
        iota(name.begin(), name.end(), 0);
        shuffle(name.begin() + 1, name.end(), rng);
        for (int i = 1; i < m; i++) par[name[i]] = name[rng() % i];
        for (int v = 0; v < m; v++) for (int u = v; u != -1; u = par[u]) sz[u]++;
        CHECK(teamSizes(par) == sz);
    }

    for (int it = 0; it < 2000; it++) {
        int t = rng() % 5;
        stringstream in, want, out;
        in << t << "\n";
        while (t--) {
            int n = rng() % 5;
            in << n << "\n";
            long long s = 0;
            for (int i = 0; i < n; i++) { long long x = (long long)(rng() % 2000000000001ULL) - 1000000000000LL; s += x; in << x << " "; }
            want << s << "\n";
        }
        auto *a = cin.rdbuf(in.rdbuf()), *b = cout.rdbuf(out.rdbuf());
        CHECK(contestMain() == 0);
        cin.rdbuf(a); cout.rdbuf(b); cin.clear();
        CHECK(out.str() == want.str());
    }

    int n = 1000000;
    vector<long long> a(n);
    for (auto& x : a) x = rng() % 2000000000000ULL;
    double t = now();
    nearestPrevious(a);
    fprintf(stderr, "nearest %.2f\n", now() - t); t = now();
    for (auto& x : a) x %= 1000000000;
    mergeCost(a);
    fprintf(stderr, "piles %.2f\n", now() - t); t = now();
    vector<Job> jobs(n);
    for (auto& j : jobs) j = {(int)(rng() % 1000), (long long)rng() % 100};
    jobOrder(jobs);
    vector<int> par(n, -1);
    for (int i = 1; i < n; i++) par[i] = rng() % i;
    teamSizes(par);
    fprintf(stderr, "jobs, teams %.2f\n", now() - t);
    CHECK(now() - t < 5);
}
