#include "eulerian-paths/euler_trail.hpp"
#include "eulerian-paths/de_bruijn.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using Edges = vector<pair<int, int>>;

bool brute(const Edges& e, bool dir, int v, int mask, bool closed, int start) {
    if (mask == (1 << e.size()) - 1) return !closed || v == start;
    for (int i = 0; i < (int)e.size(); i++) {
        if (mask >> i & 1) continue;
        auto [a, b] = e[i];
        if (a == v && brute(e, dir, b, mask | 1 << i, closed, start)) return true;
        if (!dir && b == v && brute(e, dir, a, mask | 1 << i, closed, start)) return true;
    }
    return false;
}
void valid(int n, const Edges& e, bool dir, const Trail& t) {
    CHECK(t.vertices.size() == e.size() + 1 && t.edges.size() == e.size());
    vector<char> used(e.size(), 0);
    for (int v : t.vertices) CHECK(0 <= v && v < n);
    for (int i = 0; i < (int)e.size(); i++) {
        int id = t.edges[i], a = t.vertices[i], b = t.vertices[i + 1];
        CHECK(!used[id]);
        used[id] = 1;
        CHECK((e[id] == make_pair(a, b)) || (!dir && e[id] == make_pair(b, a)));
    }
}

int main() {
    mt19937 rng(1);
    int yes = 0;
    for (int it = 0; it < 60000; it++) {
        int n = 1 + rng() % 5, m = rng() % 8;
        bool dir = rng() % 2;
        Edges e(m);
        for (auto& [a, b] : e) a = rng() % n, b = rng() % n;
        if (rng() % 2) {  // make a trail exist more often
            int v = rng() % n;
            for (auto& [a, b] : e) a = v, b = v = rng() % n;
            shuffle(e.begin(), e.end(), rng);
        }
        bool open = false, closed = false;
        for (int s = 0; s < n; s++) open |= brute(e, dir, s, 0, false, s), closed |= brute(e, dir, s, 0, true, s);
        Trail t = eulerTrail(n, e, dir);
        CHECK(t.exists == open);
        if (!open) continue;
        yes++;
        valid(n, e, dir, t);
        CHECK(closed == (t.vertices.front() == t.vertices.back()));
    }
    CHECK(yes > 10000);
    for (int k = 1; k <= 5; k++) for (int len = 1; len <= 7; len++) {
        auto s = deBruijn(k, len);
        int total = 1;
        for (int i = 0; i < len; i++) total *= k;
        CHECK((int)s.size() == total);
        set<vector<int>> words;
        for (int i = 0; i < total; i++) {
            vector<int> w;
            for (int j = 0; j < len; j++) w.push_back(s[(i + j) % total]);
            for (int x : w) CHECK(0 <= x && x < k);
            words.insert(w);
        }
        CHECK((int)words.size() == total);
    }
    for (bool dir : {false, true}) {
        int n = 200000, m = 1000000, v = 0;
        Edges e(m);
        for (auto& [a, b] : e) a = v, b = v = rng() % n;
        shuffle(e.begin(), e.end(), rng);
        Trail t = eulerTrail(n, e, dir);
        CHECK(t.exists);
        valid(n, e, dir, t);
        for (auto& [a, b] : e) a = b = 0;  // a million self-loops at one vertex
        t = eulerTrail(1, e, dir);
        CHECK(t.exists);
        valid(1, e, dir, t);
    }
    CHECK(deBruijn(2, 20).size() == 1 << 20);
}
