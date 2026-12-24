#include "suffix-tree/ukkonen.hpp"
#include "suffix-tree/use.hpp"
#include "suffix-tree/from_suffix_array.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

static mt19937 rng(7);
string randomString(int n, int k) {
    string s(n, 'a');
    for (auto& c : s) c = 'a' + rng() % k;
    return s;
}
// Repetitive strings reach the rare branches far more often than uniform ones.
string smallCase(int maxN) {
    int n = rng() % (maxN + 1), k = rng() % 3 + 1, kind = rng() % 4;
    if (kind == 0) {
        string u = randomString(rng() % 4 + 1, k), s;
        while ((int)s.size() < n) s += u;
        s.resize(n);
        if (n && rng() % 2) s[rng() % n] = 'a' + rng() % 3;
        return s;
    }
    if (kind == 1) {
        string a = "a", b = "ab";
        while ((int)b.size() < n) { string c = b + a; a = b; b = c; }
        int from = rng() % (b.size() - n + 1);
        return b.substr(from, n);
    }
    return randomString(n, k);
}

// All strings spelled by root-to-node paths, for a structural comparison.
set<string> nodeStrings(const SuffixTree& T) {
    set<string> out;
    vector<pair<int, string>> stk = {{0, ""}};
    while (!stk.empty()) {
        auto [v, w] = stk.back();
        stk.pop_back();
        out.insert(w);
        for (int c : T.t[v].next) if (c) stk.push_back({c, w + T.s.substr(T.t[c].l, T.edgeLength(c))});
    }
    return out;
}
string labelOf(const SuffixTree& T, int target) {
    vector<pair<int, string>> stk = {{0, ""}};
    while (!stk.empty()) {
        auto [v, w] = stk.back();
        stk.pop_back();
        if (v == target) return w;
        for (int c : T.t[v].next) if (c) stk.push_back({c, w + T.s.substr(T.t[c].l, T.edgeLength(c))});
    }
    return "?";
}

int main() {
    for (int it = 0; it < 12000; it++) {
        string s = it == 0 ? "" : it == 1 ? "a" : smallCase(14), d = s + '$';
        int n = s.size();
        SuffixTree T(s);
        CHECK(T.pending == 0);
        CHECK((int)T.t.size() <= 2 * (n + 1));
        // expected nodes: suffixes, plus substrings followed by two different letters
        set<string> want = {""};
        for (int i = 0; i <= n; i++) want.insert(d.substr(i));
        map<string, set<char>> after;
        for (int i = 0; i <= n; i++) for (int l = 0; i + l <= n; l++) after[d.substr(i, l)].insert(d[i + l]);
        for (auto& [w, c] : after) if (c.size() > 1) want.insert(w);
        CHECK(nodeStrings(T) == want);
        CHECK(want.size() == T.t.size());
        for (int v = 1; v < (int)T.t.size(); v++) if (T.t[v].r != SuffixTree::OPEN)
            CHECK(labelOf(T, T.t[v].link) == labelOf(T, v).substr(1));
        vector<int> sa(n);
        iota(sa.begin(), sa.end(), 0);
        sort(sa.begin(), sa.end(), [&](int a, int b) { return s.substr(a) < s.substr(b); });
        CHECK(suffixArrayFromTree(T) == sa);
        OccurrenceCounter occ(T);
        for (int q = 0; q < 6; q++) {
            string p = q < 3 && n ? s.substr(rng() % n, rng() % 6 + 1) : randomString(rng() % 5 + 1, 3);
            int c = 0;
            for (int i = 0; i + (int)p.size() <= n; i++) c += s.compare(i, p.size(), p) == 0;
            CHECK(occ.count(p) == c);
        }
        // the same tree from the arrays, with the terminator in the string
        vector<int> sb = {n};
        sb.insert(sb.end(), sa.begin(), sa.end());
        vector<int> lcp(n + 1);
        for (int k = 1; k <= n; k++) while (d[sb[k] + lcp[k]] == d[sb[k - 1] + lcp[k]]) lcp[k]++;
        TreeFromArray A(sb, lcp);
        multiset<pair<int, int>> x, y;               // (depth, depth of the parent)
        for (int v = 1; v < (int)A.parent.size(); v++) x.insert({A.depth[v], A.depth[A.parent[v]]});
        vector<pair<int, int>> stk = {{0, 0}};
        while (!stk.empty()) {
            auto [v, dep] = stk.back();
            stk.pop_back();
            for (int c : T.t[v].next) if (c) y.insert({dep + T.edgeLength(c), dep}), stk.push_back({c, dep + T.edgeLength(c)});
        }
        CHECK(x == y);
        for (int i = 0; i <= n; i++) CHECK(A.depth[A.leafOf[i]] == n + 1 - i);
        for (int i = 0; i <= n; i++) for (int j = 0; j < i; j++) {   // LCA depth = LCP
            set<int> up;
            for (int v = A.leafOf[i]; v != -1; v = A.parent[v]) up.insert(v);
            int v = A.leafOf[j], h = 0;
            while (!up.count(v)) v = A.parent[v];
            while (d[i + h] == d[j + h]) h++;
            CHECK(A.depth[v] == h);
        }
    }
    for (int k : {1, 2, 26}) {
        string s = randomString(1000000, k);
        auto t0 = clock();
        SuffixTree T(s);
        cout << "k=" << k << " " << double(clock() - t0) / CLOCKS_PER_SEC << " s, nodes " << T.t.size() << "\n";
        CHECK((int)suffixArrayFromTree(T).size() == 1000000);
    }
}
