#include "online-dynamic-connectivity/euler_forest.hpp"
#include "online-dynamic-connectivity/hdt.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
#define TIMED(name, limit, ...) do { auto t0 = chrono::steady_clock::now(); __VA_ARGS__; \
    double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count(); \
    cerr << name << " " << s << " s\n"; CHECK(s < limit); } while (0)

int main() {
    mt19937 rng(6);
    for (int it = 0; it < 6000; it++) {
        int n = rng() % 9 + 1, q = rng() % 60, bias = rng() % 3 + 1;
        DynamicConnectivity dc(n); vector<array<int,3>> live;
        for (int k = 0; k < q; k++) {
            if (live.empty() || rng() % 4 < (unsigned)bias) { int u = rng() % n, v = rng() % n; live.push_back({dc.insert(u, v), u, v}); }
            else { int i = rng() % live.size(); dc.erase(live[i][0]); live[i] = live.back(); live.pop_back(); }
            vector<int> c(n); iota(c.begin(), c.end(), 0);
            for (int r = 0; r < n; r++) for (auto& e : live) c[e[1]] = c[e[2]] = min(c[e[1]], c[e[2]]);
            int comps = 0;
            for (int a = 0; a < n; a++) {
                comps += c[a] == a;
                CHECK(dc.componentSize(a) == count(c.begin(), c.end(), c[a]));
                for (int b = 0; b < n; b++) CHECK(dc.connected(a, b) == (c[a] == c[b]));
            }
            CHECK(comps == dc.components);
        }
    }
    int n = 100000, q = 300000;
    TIMED("random n=1e5 q=3e5", 8, { DynamicConnectivity dc(n); vector<int> live;
        for (int k = 0; k < q; k++) { if (live.size() < 100000 || rng() % 2) live.push_back(dc.insert(rng() % n, rng() % n)); else { int i = rng() % live.size(); dc.erase(live[i]); live[i] = live.back(); live.pop_back(); } dc.connected(rng() % n, rng() % n); } });
    TIMED("path deleted by halves", 8, { DynamicConnectivity dc(n); vector<int> id;
        for (int i = 0; i + 1 < n; i++) id.push_back(dc.insert(i, i + 1));
        for (int i = 0; i + 2 < n; i += 2) dc.insert(i, i + 2);
        for (int step = n / 2; step; step /= 2) for (int i = step - 1; i + 1 < n; i += 2 * step) if (id[i] >= 0) dc.erase(id[i]), id[i] = -1;
        for (int e : id) if (e >= 0) dc.erase(e);
        CHECK(dc.componentSize(0) == n / 2); });
}
