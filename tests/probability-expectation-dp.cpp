#include "probability-expectation-dp/inverse.hpp"
#include "probability-expectation-dp/empty_boxes.hpp"
#include "probability-expectation-dp/best_stop.hpp"
#include "probability-expectation-dp/climb.hpp"
#include "probability-expectation-dp/hitting_time.hpp"
#include "probability-expectation-dp/tree_walk.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
const long long P = 998244353;

// The fraction x/y = v (mod P) with the smallest entries, by the Euclidean algorithm.
double toReal(long long v, bool& small) {
    long long a = P, b = v, s = 0, t = 1;
    while (b > 20000) { long long q = a / b; a -= q * b; swap(a, b); s -= q * t; swap(s, t); }
    small = llabs(t) <= 20000;
    return (double)b / t;
}
// Expected moves by following the probabilities for a long time.
vector<double> follow(const vector<vector<double>>& p, const vector<bool>& stop) {
    int n = p.size();
    vector<double> e(n, 0);
    for (int it = 0; it < 6000; it++) {
        auto g = e;
        for (int i = 0; i < n; i++) if (!stop[i]) {
            g[i] = 1;
            for (int j = 0; j < n; j++) g[i] += p[i][j] * e[j];
        }
        swap(e, g);
    }
    return e;
}
double bruteStop(int rolls, int sides) {   // tries every threshold rule for each time
    double best = 0;
    vector<int> t(rolls, 1);
    while (true) {
        double alive = 1, value = 0;
        for (int k = 0; k < rolls; k++) {
            int lo = k == rolls - 1 ? 1 : t[k], cnt = 0;
            for (int x = lo; x <= sides; x++) value += alive * x / sides, cnt++;
            alive *= 1 - (double)cnt / sides;
        }
        best = max(best, value);
        int k = 0;
        while (k < rolls && t[k] == sides) t[k++] = 1;
        if (k == rolls) return best;
        t[k]++;
    }
}

int main() {
    mt19937 rng(5);
    int compared = 0, total = 0;
    auto same = [&](long long v, double want) {
        bool small;
        double got = toReal(v, small);
        total++;
        if (small) { compared++; CHECK(abs(got - want) < 1e-6 * max(1.0, want)); }
    };
    for (int n = 1; n <= 5; n++) for (int k = 0; k <= 6; k++) {
        long long s1 = 0, s2 = 0, all = 1;
        for (int i = 0; i < k; i++) all *= n;
        for (int c = 0; c < all; c++) {
            int used = 0;
            for (int i = 0, x = c; i < k; i++, x /= n) used |= 1 << (x % n);
            long long e = n - __builtin_popcount(used);
            s1 += e, s2 += e * e;
        }
        auto [m1, m2] = emptyBoxes(n, k, P);
        CHECK(m1 == s1 % P * inverse(all, P) % P && m2 == s2 % P * inverse(all, P) % P);
    }
    for (int r = 1; r <= 4; r++) for (int s = 1; s <= 6; s++)
        CHECK(abs(bestStop(r, s) - bruteStop(r, s)) < 1e-9);

    for (int it = 0; it < 3000; it++) {
        // climbing, compared with the general solver and with a direct simulation
        int n = rng() % 5;
        vector<long long> up(n);
        vector<int> fall(n);
        vector<vector<long long>> p(n + 1, vector<long long>(n + 1, 0));
        vector<vector<double>> d(n + 1, vector<double>(n + 1, 0));
        for (int i = 0; i < n; i++) {
            int den = 2 + rng() % 2, num = 1 + rng() % den;
            up[i] = num * inverse(den, P) % P;
            fall[i] = rng() % (i + 1);
            p[i][i + 1] = up[i], d[i][i + 1] = (double)num / den;
            p[i][fall[i]] = (1 - up[i] + P) % P, d[i][fall[i]] = 1 - (double)num / den;
        }
        vector<bool> stop(n + 1, false);
        stop[n] = true;
        long long t = expectedTries(up, fall, P);
        CHECK(t == hittingTimes(p, stop, P)[0]);
        if (it < 600) same(t, follow(d, stop)[0]);
    }
    for (int it = 0; it < 1500; it++) {
        // random chains
        int n = 1 + rng() % 4;
        vector<vector<long long>> p(n, vector<long long>(n));
        vector<vector<double>> d(n, vector<double>(n));
        vector<bool> stop(n);
        for (int i = 0; i < n; i++) {
            stop[i] = i == n - 1 || rng() % 5 == 0;
            vector<int> w(n);
            int sum = 0;
            for (auto& x : w) sum += x = rng() % 3;
            if (sum == 0) w[n - 1] = sum = 1;
            for (int j = 0; j < n; j++) p[i][j] = w[j] * inverse(sum, P) % P, d[i][j] = (double)w[j] / sum;
        }
        vector<bool> good = stop;
        for (int r = 0; r < n; r++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++)
            if (d[i][j] > 0 && good[j]) good[i] = true;
        if (count(good.begin(), good.end(), false)) continue;
        auto e = hittingTimes(p, stop, P);
        auto f = follow(d, stop);
        CHECK((int)e.size() == n);
        for (int i = 0; i < n; i++) same(e[i], f[i]);
    }
    for (int it = 0; it < 3000; it++) {
        // trees: compare with the general solver, with one extra state for "halted"
        int n = 1 + rng() % 8;
        vector<vector<int>> adj(n);
        for (int v = 1; v < n; v++) { int u = rng() % v; adj[u].push_back(v); adj[v].push_back(u); }
        vector<long long> halt(n);
        for (auto& h : halt) h = (rng() % 3) * inverse(2 + rng() % 5, P) % P;
        halt[rng() % n] = 1;
        vector<vector<long long>> p(n + 1, vector<long long>(n + 1, 0));
        vector<bool> stop(n + 1, false);
        stop[n] = true;
        for (int v = 0; v < n; v++) {
            p[v][n] = halt[v];
            for (int u : adj[v]) p[v][u] = (1 - halt[v] + P) * inverse(adj[v].size(), P) % P;
        }
        auto e = hittingTimes(p, stop, P);
        auto w = treeWalk(adj, halt, P);
        CHECK((int)e.size() == n + 1);
        // the solver also counts the final move into "halted": exactly one per walk
        for (int v = 0; v < n; v++) CHECK((w[v] + 1) % P == e[v]);
    }
    CHECK(compared > total / 2);
    int n = 400;
    vector<vector<long long>> p(n, vector<long long>(n));
    vector<bool> stop(n, false);
    stop[0] = true;
    for (auto& r : p) {
        long long s = 0;
        for (auto& x : r) s += x = rng() % 1000 + 1;
        long long inv = inverse(s, P);
        for (auto& x : r) x = x * inv % P;
    }
    CHECK((int)hittingTimes(p, stop, P).size() == n);
    n = 200000;
    vector<vector<int>> path(n);
    for (int v = 1; v < n; v++) path[v - 1].push_back(v), path[v].push_back(v - 1);
    vector<long long> halt(n, 0);
    halt[0] = 1;
    CHECK(treeWalk(path, halt, P)[n - 1] == (long long)(n - 1) * (n - 1) % P);
    vector<long long> up(n, inverse(2, P));
    CHECK(expectedTries(up, vector<int>(n, 0), P) == (power(2, n + 1, P) - 2 + P) % P);
}
