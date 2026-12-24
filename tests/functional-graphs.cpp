#include "functional-graphs/rho.hpp"
#include "functional-graphs/jump.hpp"
#include "functional-graphs/functional_graph.hpp"
#include "functional-graphs/cactus.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

// simple cycles by brute force: closed walks from their smallest vertex
void cyclesFrom(const vector<vector<int>>& g, int s, vector<int>& path, vector<char>& in, set<vector<int>>& res) {
    for (int u : g[path.back()]) {
        if (u == s && path.size() >= 3) {
            auto p = path;
            if (p[1] > p.back()) reverse(p.begin() + 1, p.end());
            res.insert(p);
        }
        if (u <= s || in[u]) continue;
        in[u] = 1; path.push_back(u);
        cyclesFrom(g, s, path, in, res);
        in[u] = 0; path.pop_back();
    }
}

void tests() {
    mt19937 rng(1);
    for (int it = 0; it < 30000; it++) {
        int n = 1 + rng() % 10;
        vector<int> to(n);
        for (int& x : to) x = rng() % n;
        FunctionalGraph fg(to);
        Jumper jp(to, 1000);
        for (int s = 0; s < n; s++) {
            vector<int> when(n, -1);
            int v = s, t = 0;
            while (when[v] == -1) when[v] = t++, v = to[v];
            int tail = when[v], len = t - when[v];
            CHECK(findCycle(s, [&](int x) { return to[x]; }) == make_pair((long long)tail, (long long)len));
            CHECK(fg.depth[s] == tail && fg.entry[s] == v);
            CHECK(fg.cycleLength[fg.cycleId[v]] == len);
            CHECK((fg.cycleId[s] != -1) == (tail == 0));
            for (int u = 0; u < n; u++) CHECK(fg.distance(s, u) == when[u]);
            int k = rng() % 1001, w = s;
            for (int i = 0; i < k; i++) w = to[w];
            CHECK(jp.jump(s, k) == w);
            CHECK(jp.jump(s, 0) == s);
        }
    }
    CHECK(FunctionalGraph(vector<int>()).depth.empty());
    int cacti = 0;
    for (int it = 0; it < 20000; it++) {
        int n = 1 + rng() % 7;
        set<pair<int, int>> es;
        for (int i = 1; i < n; i++) es.insert({(int)(rng() % i), i});
        for (int k = n > 1 ? rng() % 4 : 0; k--;) {
            int a = rng() % n, b = rng() % n;
            if (a != b) es.insert({min(a, b), max(a, b)});
        }
        vector<vector<int>> g(n);
        for (auto [a, b] : es) g[a].push_back(b), g[b].push_back(a);
        for (auto& r : g) shuffle(r.begin(), r.end(), rng);
        set<vector<int>> want, got;
        for (int s = 0; s < n; s++) {
            vector<int> p = {s};
            vector<char> in(n, 0);
            cyclesFrom(g, s, p, in, want);
        }
        map<pair<int, int>, int> times;
        bool ok = true;
        for (auto& c : want) for (int i = 0; i < (int)c.size(); i++) {
            int a = c[i], b = c[(i + 1) % c.size()];
            if (++times[{min(a, b), max(a, b)}] > 1) ok = false;
        }
        Cactus ca(g);
        CHECK(ca.ok == ok);
        if (!ok) continue;
        cacti++;
        long long product = 1, trees = 0;
        for (auto c : ca.cycles) {
            product *= c.size();
            rotate(c.begin(), min_element(c.begin(), c.end()), c.end());
            if (c[1] > c.back()) reverse(c.begin() + 1, c.end());
            got.insert(c);
        }
        CHECK(want == got && got.size() == ca.cycles.size());
        CHECK(2 * (int)es.size() <= 3 * (n - 1));
        vector<pair<int, int>> e(es.begin(), es.end());
        for (int s = 0; s < 1 << e.size(); s++) {  // spanning trees = product of lengths
            if (__builtin_popcount(s) != n - 1) continue;
            vector<int> c(n);
            iota(c.begin(), c.end(), 0);
            for (int r = 0; r < n; r++) for (int i = 0; i < (int)e.size(); i++)
                if (s >> i & 1) c[e[i].first] = c[e[i].second] = min(c[e[i].first], c[e[i].second]);
            trees += count(c.begin(), c.end(), 0) == n;
        }
        CHECK(trees == product);
    }
    CHECK(cacti > 3000);
    {
        int n = 200000;
        for (int kind = 0; kind < 3; kind++) {
            vector<int> to(n);
            for (int i = 0; i < n; i++) to[i] = kind == 0 ? rng() % n : kind == 1 ? (i + 1) % n : max(0, i - 1);
            FunctionalGraph fg(to);
            for (int q = 0; q < 200000; q++) {
                int a = rng() % n, b = rng() % n, d = fg.distance(a, b);
                if (kind == 1) CHECK(d == (b - a + n) % n);
                if (kind == 2) CHECK(d == (a >= b ? a - b : -1));
            }
        }
        vector<int> to(n);
        for (int i = 0; i < n; i++) to[i] = (i + 1) % n;
        CHECK(Jumper(to, 1000000000000000000LL).jump(5, 1000000000000000000LL) == (5 + 1000000000000000000LL) % n);
        long long mod = 1000000007;
        auto f = [&](long long x) { return (x * x + 1) % mod; };
        auto [tail, len] = findCycle(2LL, f);
        unordered_map<long long, int> when;
        long long x = 2; int t = 0;
        while (!when.count(x)) when[x] = t++, x = f(x);
        CHECK(tail == when[x] && len == t - when[x]);
        vector<vector<int>> g(n);  // chain of triangles
        for (int i = 0; i + 2 < n; i += 2)
            for (auto [a, b] : {pair{i, i + 1}, {i + 1, i + 2}, {i + 2, i}}) g[a].push_back(b), g[b].push_back(a);
        g[n - 2].push_back(n - 1), g[n - 1].push_back(n - 2);
        Cactus ca(g);
        CHECK(ca.ok && (int)ca.cycles.size() == (n - 1) / 2);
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
