#include "palindromic-tree/eertree.hpp"
#include "palindromic-tree/factorisation.hpp"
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

bool isPal(const string& w) { return equal(w.begin(), w.end(), w.rbegin()); }

int main() {
    for (int it = 0; it < 30000; it++) {
        string s = it == 0 ? "" : it == 1 ? "a" : smallCase(18);
        int n = s.size();
        Eertree t;
        set<string> seen;
        for (int i = 0; i < n; i++) {
            bool fresh = t.add(s[i]);
            string longest;
            for (int j = i; j >= 0; j--) if (isPal(s.substr(j, i - j + 1))) longest = s.substr(j, i - j + 1);
            CHECK(t.len[t.last] == (int)longest.size());
            CHECK(fresh == seen.insert(longest).second);
        }
        map<string, long long> count;
        for (int i = 0; i < n; i++) for (int l = 1; i + l <= n; l++)
            if (isPal(s.substr(i, l))) count[s.substr(i, l)]++;
        CHECK(count.size() + 2 == t.len.size());
        // spell every node and compare counts and links
        vector<string> word(t.len.size());
        auto occ = t.occurrences();
        for (int v = 0; v < (int)t.len.size(); v++) for (int c = 0; c < 26; c++) if (int u = t.next[v][c])
            word[u] = v == 0 ? string(1, 'a' + c) : (char)('a' + c) + word[v] + (char)('a' + c);
        for (int v = 2; v < (int)t.len.size(); v++) {
            CHECK(count.at(word[v]) == occ[v]);
            string suf = word[v].substr(1);
            while (!isPal(suf)) suf = suf.substr(1);
            CHECK(word[t.link[v]] == suf && t.link[v] != 0);
        }
        vector<int> best(n + 1, n + 1);
        best[0] = 0;
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++)
            if (isPal(s.substr(j, i - j))) best[i] = min(best[i], best[j] + 1);
        CHECK(best == fewestPalindromes(s));
    }
    string fib = "a", b = "ab";
    while (fib.size() < 1000000) { string c = b + fib; fib = b; b = c; }
    fib.resize(1000000);
    for (string s : {string(1000000, 'a'), randomString(1000000, 2), randomString(1000000, 26), fib}) {
        auto t0 = clock();
        auto best = fewestPalindromes(s);
        CHECK(best.back() >= 1);
        cout << best.back() << " " << double(clock() - t0) / CLOCKS_PER_SEC << " s\n";
    }
}
