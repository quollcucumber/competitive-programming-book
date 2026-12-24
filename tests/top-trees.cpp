#include "top-trees/static_top_tree.hpp"
#include "top-trees/independent_set.hpp"
#include "top-trees/connected_sets.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
typedef long long ll;
mt19937 rng(5);

struct ShapeRule {                                       // checks the promises made to a rule
    struct Cluster { int top, bottom; vector<int> v; };
    vector<int> parent;
    Cluster edge(int v) const { return {parent[v], v, {v}}; }
    static vector<int> both(const Cluster& a, const Cluster& b) {
        vector<int> r = a.v; r.insert(r.end(), b.v.begin(), b.v.end());
        sort(r.begin(), r.end()); CHECK(adjacent_find(r.begin(), r.end()) == r.end());
        return r;
    }
    Cluster compress(const Cluster& a, const Cluster& b) const {
        CHECK(a.bottom == b.top); return {a.top, b.bottom, both(a, b)};
    }
    Cluster rake(const Cluster& a, const Cluster& b) const {
        CHECK(a.top == b.top); return {a.top, a.bottom, both(a, b)};
    }
};
vector<vector<int>> makeTree(int n, int kind, vector<int>& name, vector<int>& parent) {
    name.resize(n + 1); iota(name.begin(), name.end(), 0); shuffle(name.begin() + 1, name.end(), rng);
    vector<vector<int>> adj(n + 1); parent.assign(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        int p = kind == 0 ? 1 + rng() % (i - 1) : kind == 1 ? i - 1 : kind == 2 ? 1 : kind == 3 ? i / 2
              : kind == 4 ? (i % 2 ? i - 1 : max(1, i - 2)) : max(1, i - 1 - (int)(rng() % 3));
        adj[name[i]].push_back(name[p]); adj[name[p]].push_back(name[i]); parent[name[i]] = name[p];
    }
    return adj;
}
int main() {
    { // the example in the text
        vector<vector<int>> adj(7);
        for (auto [a, b] : {pair{1, 2}, {1, 3}, {2, 4}, {2, 5}, {3, 6}}) adj[a].push_back(b), adj[b].push_back(a);
        StaticTopTree<IndependentSetRule> t(adj, 1, {{0, 4, 6, 3, 5, 2, 7}});
        auto show = [&] {
            for (int x = 1; x < (int)t.t.size(); x++) {
                auto& c = t.t[x];
                cerr << x << ":" << (c.isRake ? "R" : "C") << c.left << "," << c.right << " ";
                for (auto& r : c.data) for (ll y : r) cerr << (y < -1e9 ? "-" : to_string(y)) << " ";
                cerr << "| ";
            }
            cerr << "\n";
        };
        show(); CHECK(IndependentSetRule::answer(t.all()) == 18);
        t.rule.weight[6] = 1; t.update(6); show(); CHECK(IndependentSetRule::answer(t.all()) == 12);
        StaticTopTree<ConnectedSetsRule> s(adj, 1, {vector<char>(7, 1)});
        cerr << "sets " << ConnectedSetsRule::answer(s.all()) << "\n";
    }
    for (int it = 0; it < 6000; it++) {
        int n = 1 + rng() % 10; vector<int> name, par;
        auto adj = makeTree(n, rng() % 6, name, par);
        StaticTopTree<ShapeRule> shape(adj, name[1], {par});
        CHECK((int)shape.all().v.size() == n); CHECK(shape.all().top == 0); CHECK((int)shape.t.size() == 2 * n);
        vector<ll> w(n + 1); vector<char> on(n + 1);
        for (int i = 1; i <= n; i++) w[i] = rng() % 20, on[i] = rng() % 4 > 0;
        StaticTopTree<IndependentSetRule> a(adj, name[1], {w});
        StaticTopTree<ConnectedSetsRule> b(adj, name[1], {on});
        for (int q = 0; q < 5; q++) {
            ll best = 0, sets = 0;
            for (int m = 1; m < 1 << n; m++) {
                bool ok = true, all = true; ll s = 0; int edges = 0;
                for (int v = 1; v <= n; v++) if (m >> (v - 1) & 1) {
                    s += w[v]; all &= on[v];
                    if (par[v] && (m >> (par[v] - 1) & 1)) ok = false, edges++;
                }
                if (ok) best = max(best, s);
                if (all && edges == __builtin_popcount(m) - 1) sets++;
            }
            CHECK(IndependentSetRule::answer(a.all()) == best);
            CHECK(ConnectedSetsRule::answer(b.all()) == sets);
            int v = 1 + rng() % n;
            a.rule.weight[v] = w[v] = rng() % 20; a.update(v);
            b.rule.on[v] = on[v] = !on[v]; b.update(v);
        }
    }
    for (int kind = 0; kind < 6; kind++) {
        auto t0 = chrono::steady_clock::now();
        int n = 200000; vector<int> name, par;
        auto adj = makeTree(n, kind, name, par);
        vector<ll> w(n + 1); for (auto& x : w) x = rng() % 1000000000;
        StaticTopTree<IndependentSetRule> a(adj, name[1], {w});
        ll check = 0;
        for (int q = 0; q < 200000; q++) {
            int v = 1 + rng() % n; a.rule.weight[v] = w[v] = rng() % 1000000000; a.update(v);
            check ^= IndependentSetRule::answer(a.all());
        }
        StaticTopTree<IndependentSetRule> fresh(adj, name[1], {w});
        CHECK(fresh.all() == a.all());
        int depth = 0;
        vector<int> d(a.t.size());
        for (int x = a.t.size() - 1; x > 0; x--) d[x] = a.t[x].up ? d[a.t[x].up] + 1 : 0, depth = max(depth, d[x]);
        double s = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
        cerr << "kind " << kind << " depth " << depth << " time " << s << "\n";
        CHECK(depth <= 60); CHECK(s < 4);
    }
}
