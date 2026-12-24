#include "cdq-divide-conquer/dominance3d.hpp"
#include "cdq-divide-conquer/dynamic_rectangle_sum.hpp"
#include "cdq-divide-conquer/chain_dp.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

int main() {
    mt19937 rng(5);
    for (int it = 0; it < 20000; it++) {
        int n = rng() % 12, V = rng() % 6 + 1;
        vector<Point3> p(n);
        auto val = [&] { return it % 50 == 0 ? (rng() % 2 ? INT_MAX : INT_MIN) : int(rng() % V) - 2; };
        for (auto& q : p) q = {val(), val(), val()};
        auto r = countDominated(p);
        for (int i = 0; i < n; i++) {
            int c = 0;
            for (int j = 0; j < n; j++)
                c += j != i && p[j].a <= p[i].a && p[j].b <= p[i].b && p[j].c <= p[i].c;
            CHECK(c == r[i]);
        }
        vector<int> x(n), y(n);
        for (int& v : x) v = val();
        for (int& v : y) v = val();
        auto best = longestChains(x, y);
        vector<int> dp(n, 1);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) if (x[j] < x[i] && y[j] < y[i]) dp[i] = max(dp[i], dp[j] + 1);
            CHECK(dp[i] == best[i]);
        }
        RectangleSums rs;
        vector<array<long long, 3>> pts;
        vector<long long> want;
        int ops = rng() % 25;
        for (int k = 0; k < ops; k++) {
            if (rng() % 2) {
                int a = val(), b = val();
                long long w = int(rng() % 21) - 10;
                pts.push_back({a, b, w});
                rs.addPoint(a, b, w);
            } else {
                int a = val(), b = val(), c = val(), d = val();
                if (a > c) swap(a, c);
                if (b > d) swap(b, d);
                long long s = 0;
                for (auto& q : pts) if (a <= q[0] && q[0] < c && b <= q[1] && q[1] < d) s += q[2];
                want.push_back(s);
                CHECK(rs.askRectangle(a, b, c, d) == (int)want.size() - 1);
            }
        }
        CHECK(rs.run() == want);
    }
    auto timed = [&](const char* name, auto f) {
        auto t = chrono::steady_clock::now();
        f();
        cerr << name << " " << chrono::duration<double>(chrono::steady_clock::now() - t).count() << "\n";
    };
    int n = 200000;
    vector<Point3> p(n);
    vector<int> x(n), y(n);
    for (int i = 0; i < n; i++) p[i] = {i, i, i}, x[i] = rng(), y[i] = rng();
    timed("dominance", [&] { auto r = countDominated(p); for (int i = 0; i < n; i++) CHECK(r[i] == i); });
    timed("chain", [&] { CHECK(longestChains(x, y).size() == size_t(n)); });
    iota(x.begin(), x.end(), 0);
    CHECK(longestChains(x, x).back() == n);
    RectangleSums rs;
    long long total = 0;
    vector<long long> want;
    for (int i = 0; i < n; i++) {
        if (i % 2) want.push_back(total), rs.askRectangle(0, 0, 1 << 30, 1 << 30);
        else rs.addPoint(rng() % (1 << 30), rng() % (1 << 30), i), total += i;
    }
    timed("rectangles", [&] { CHECK(rs.run() == want); });
}
