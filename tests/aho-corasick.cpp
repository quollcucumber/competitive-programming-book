#include "aho-corasick/aho_corasick.hpp"
#include "aho-corasick/search.hpp"
#include "aho-corasick/avoid.hpp"
#include "aho-corasick/fail_tree.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(7);
string rnd(int n, int k) { string s(n, 0); for (auto& c : s) c = char(97 + rng() % k); return s; }
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }

int occ(const string& t, const string& w) {
    int c = 0;
    for (size_t i = 0; i + w.size() <= t.size(); i++) c += t.compare(i, w.size(), w) == 0;
    return c;
}
int main() {
    {   // the example in the text
        vector<string> w = {"acab", "cab", "ca", "abc"};
        AhoCorasick ac;
        for (int i = 0; i < 4; i++) ac.addWord(w[i], i);
        ac.build();
        CHECK(ac.go.size() == 10);
        CHECK((ac.fail == vector<int>{0, 0, 5, 6, 7, 0, 1, 8, 0, 5}));
        CHECK((ac.out == vector<int>{0, 0, 0, 6, 7, 0, 0, 0, 0, 0}));
        vector<int> seen;
        int v = 0;
        for (char c : string("acabca")) seen.push_back(v = ac.go[v][c - 'a']);
        CHECK((seen == vector<int>{1, 2, 3, 4, 9, 6}));
        AhoCorasick b;
        b.addWord("aa", 0); b.addWord("bab", 1);
        b.build();
        long long want[] = {1, 2, 3, 4, 4};
        for (int L = 0; L < 5; L++) {
            long long c = 0;
            for (int m = 0; m < 1 << L; m++) {
                string s;
                for (int i = 0; i < L; i++) s += char('a' + (m >> i & 1));
                c += !occ(s, "aa") && !occ(s, "bab");
            }
            CHECK(countAvoiding(b, L, 2) == c && c == want[L]);
        }
    }
    for (int it = 0; it < 15000; it++) {
        int k = 1 + rng() % 3, m = rng() % 6;
        vector<string> w(m);
        for (auto& x : w) x = rnd(1 + rng() % 4, k);
        AhoCorasick ac;
        vector<int> node;
        for (int i = 0; i < m; i++) node.push_back(ac.addWord(w[i], i));
        ac.build();
        string t = rnd(rng() % 14, k);
        auto c = countOccurrences(ac, node, t);
        for (int i = 0; i < m; i++) CHECK(c[i] == occ(t, w[i]));
        set<pair<int, int>> got, want;
        int calls = 0;
        listOccurrences(ac, t, [&](int e, int id) { got.insert({e, id}); calls++; });
        for (int i = 0; i < m; i++) for (size_t p = 0; p + w[i].size() <= t.size(); p++)
            if (t.compare(p, w[i].size(), w[i]) == 0) want.insert({int(p + w[i].size()) - 1, i});
        CHECK(got == want && calls == (int)want.size());
        if (it % 5 == 0) {
            int L = rng() % 7;
            long long cnt = 0, all = 1;
            for (int i = 0; i < L; i++) all *= k;
            for (int code = 0; code < all; code++) {
                string s;
                for (int i = 0, x = code; i < L; i++, x /= k) s += char('a' + x % k);
                bool ok = true;
                for (auto& x : w) ok &= !occ(s, x);
                cnt += ok;
            }
            CHECK(countAvoiding(ac, L, k) == cnt);
        }
        vector<pair<int, int>> q;
        for (int a = 0; a < m; a++) for (int b = 0; b < m; b++) q.push_back({a, b});
        auto r = occurrencesInWords(w, q);
        for (size_t i = 0; i < q.size(); i++) CHECK(r[i] == occ(w[q[i].second], w[q[i].first]));
    }
    double t0 = now();
    AhoCorasick ac;                        // a, aa, aaa, ...: total length about 5e5
    vector<int> node;
    vector<string> words;
    for (int i = 1; i <= 1000; i++) {
        words.push_back(string(i, 'a'));
        node.push_back(ac.addWord(words.back(), i));
    }
    ac.addWord(rnd(500000, 26), 0);
    ac.build();
    auto c = countOccurrences(ac, node, string(1000000, 'a'));
    for (int i = 1; i <= 1000; i++) CHECK(c[i - 1] == 1000000 - i + 1);
    vector<pair<int, int>> q;
    for (int i = 0; i < 200000; i++) q.push_back({rng() % 1000, rng() % 1000});
    auto r = occurrencesInWords(words, q);
    for (int i = 0; i < 200000; i++) CHECK(r[i] == max(0, q[i].second - q[i].first + 1));
    CHECK(now() - t0 < 4);
}
