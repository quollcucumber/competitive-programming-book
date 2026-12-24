#include "suffix-automaton/sam.hpp"
#include "suffix-automaton/counts.hpp"
#include "suffix-automaton/matching.hpp"
#include "suffix-automaton/generalised.hpp"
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

int occurrences(const string& s, const string& w) {
    int c = 0;
    for (size_t i = 0; i + w.size() <= s.size(); i++) c += s.compare(i, w.size(), w) == 0;
    return c;
}

int main() {
    for (int it = 0; it < 15000; it++) {
        string s = it == 0 ? "" : it == 1 ? "a" : smallCase(14);
        int n = s.size();
        SuffixAutomaton sam(s);
        CHECK((int)sam.st.size() <= max(2 * n, 2));
        auto occ = occurrenceCounts(sam);
        set<string> all;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++) all.insert(s.substr(i, l));
        CHECK(distinctSubstrings(sam) == (long long)all.size());
        map<vector<int>, set<string>> classes;
        map<vector<int>, int> stateOf;
        int edges = 0;
        for (auto& v : sam.st) for (int x : v.next) edges += x > 0;
        CHECK(edges <= max(3 * n, 1));
        for (auto& w : all) {
            int v = sam.find(w);
            CHECK(v > 0);
            CHECK(occ[v] == occurrences(s, w));
            CHECK(sam.st[v].firstEnd == (int)(s.find(w) + w.size()) - 1);
            CHECK((int)w.size() <= sam.st[v].len && (int)w.size() > sam.st[sam.st[v].link].len);
            vector<int> ends;
            for (int i = 0; i + (int)w.size() <= n; i++)
                if (s.compare(i, w.size(), w) == 0) ends.push_back(i + w.size() - 1);
            classes[ends].insert(w);
            auto [f, fresh] = stateOf.insert({ends, v});
            CHECK(fresh || f->second == v);
        }
        CHECK(classes.size() + 1 == sam.st.size());
        for (int q = 0; q < 5; q++) {
            string w = randomString(rng() % 5 + 1, 3);
            CHECK((sam.find(w) != -1) == (s.find(w) != string::npos));
        }
        string t = smallCase(14);
        auto m = matchingLengths(sam, t);
        for (int i = 0; i < (int)t.size(); i++) {
            int l = i + 1;
            while (l && s.find(t.substr(i + 1 - l, l)) == string::npos) l--;
            CHECK(m[i] == l);
        }

        vector<string> words(rng() % 4 + 1);
        GeneralSam g;
        int total = 0;
        for (auto& w : words) w = smallCase(7), g.add(w), total += w.size();
        CHECK((int)g.st.size() <= max(2 * total, 2));
        auto have = stringsContaining(g, words);
        map<string, int> in;
        for (auto& w : words) {
            set<string> sub;
            for (int i = 0; i < (int)w.size(); i++)
                for (int l = 1; i + l <= (int)w.size(); l++) sub.insert(w.substr(i, l));
            for (auto& x : sub) in[x]++;
        }
        map<vector<pair<int, int>>, int> endsets;
        for (auto& [w, c] : in) {
            int v = 0;
            for (char ch : w) {
                v = g.st[v].next[ch - 'a'];
                CHECK(v);
            }
            CHECK(have[v] == c);
            vector<pair<int, int>> ends;
            for (int k = 0; k < (int)words.size(); k++)
                for (int i = 0; i + w.size() <= words[k].size(); i++)
                    if (words[k].compare(i, w.size(), w) == 0) ends.push_back({k, i + w.size()});
            auto [f, fresh] = endsets.insert({ends, v});
            CHECK(fresh || f->second == v);
        }
        CHECK(endsets.size() + 1 == g.st.size());
        long long sum = 0;
        for (int v = 1; v < (int)g.st.size(); v++) sum += g.st[v].len - g.st[g.st[v].link].len;
        CHECK(sum == (long long)in.size());
    }
    // The state bound is reached by abbb...b, the edge bound by abb...bc.
    string worst = "a" + string(9, 'b');
    CHECK(SuffixAutomaton(worst).st.size() == 2 * worst.size() - 1 + 0u);
    worst += 'c';
    int edges = 0;
    for (auto& v : SuffixAutomaton(worst).st) for (int x : v.next) edges += x > 0;
    CHECK(edges == 3 * (int)worst.size() - 4);
    for (int k : {1, 2, 26}) {
        string s = randomString(1000000, k);
        auto t0 = clock();
        SuffixAutomaton sam(s);
        auto occ = occurrenceCounts(sam);
        CHECK(k > 1 || occ[sam.find("aa")] == 999999);
        cout << "k=" << k << " " << double(clock() - t0) / CLOCKS_PER_SEC << " s, states " << sam.st.size() << "\n";
    }
}
