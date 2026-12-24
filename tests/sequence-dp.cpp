#include "sequence-dp/lis.hpp"
#include "sequence-dp/lcs.hpp"
#include "sequence-dp/edit_distance.hpp"
#include "sequence-dp/hirschberg.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)

bool isSub(const string& s, const string& t) { size_t k = 0; for (char c : t) if (k < s.size() && s[k] == c) k++; return k == s.size(); }
int main() {
    mt19937 rng(1);
    for (int it = 0; it < 8000; it++) {
        int n = rng() % 10;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % (it % 2 ? 4 : 30)) - 2;
        if (n && it % 50 == 0) a[rng() % n] = INT_MAX, a[rng() % n] = INT_MIN;
        int best = 0;
        for (int m = 0; m < 1 << n; m++) {
            bool ok = true; int last = -1;
            for (int i = 0; i < n; i++) if (m >> i & 1) { if (last >= 0 && a[last] >= a[i]) ok = false; last = i; }
            if (ok) best = max(best, __builtin_popcount(m));
        }
        auto p = longestIncreasing(a);
        CHECK((int)p.size() == best);
        for (int i = 1; i < best; i++) CHECK(p[i - 1] < p[i] && a[p[i - 1]] < a[p[i]]);

        string s, t;
        int k = rng() % 4 + 1;
        for (int i = rng() % 9; i--;) s += 'a' + rng() % k;
        for (int i = rng() % 9; i--;) t += 'a' + rng() % k;
        int lc = 0;
        for (int m = 0; m < 1 << s.size(); m++) {
            string u;
            for (int i = 0; i < (int)s.size(); i++) if (m >> i & 1) u += s[i];
            if (isSub(u, t)) lc = max(lc, (int)u.size());
        }
        for (string u : {longestCommon(s, t), hirschberg(s, t)}) CHECK((int)u.size() == lc && isSub(u, s) && isSub(u, t));
        CHECK(lcsLastRow(s, t).back() == lc);
    }
    // Edit distance against breadth-first search over all strings up to length 5 on {a,b}.
    vector<string> all = {""};
    for (size_t i = 0; i < all.size(); i++) if (all[i].size() < 5) { all.push_back(all[i] + 'a'); all.push_back(all[i] + 'b'); }
    // Only strings of length at most 5 are visited: never being longer than both ends is enough,
    // because replacements and deletions can be done before insertions.
    for (auto& src : all) {
        map<string, int> d; d[src] = 0; queue<string> q; q.push(src);
        while (!q.empty()) {
            string u = q.front(); q.pop();
            auto go = [&](const string& v) { if (v.size() <= 5 && !d.count(v)) { d[v] = d[u] + 1; q.push(v); } };
            for (size_t i = 0; i <= u.size(); i++) for (char c : {'a', 'b'}) {
                go(u.substr(0, i) + c + u.substr(i));
                if (i < u.size()) { string v = u; v[i] = c; go(v); go(u.substr(0, i) + u.substr(i + 1)); }
            }
        }
        for (auto& dst : all) CHECK(editDistance(src, dst) == d[dst]);
    }
    // the numbers printed in the chapter
    CHECK(longestIncreasing({4, 7, 2, 9, 5, 3, 8}).size() == 3);
    CHECK(longestCommon("MARBLE", "AMBER") == "MBE");
    CHECK(editDistance("GRATE", "RATHER") == 3);
    CHECK((lcsLastRow("MAR", "AMBER") == vector<int>{0, 1, 1, 1, 1, 2}));
    CHECK((lcsLastRow("ELB", "REBMA") == vector<int>{0, 0, 1, 2, 2, 2}));
    // near contest limits
    vector<int> big(1000000);
    for (int& x : big) x = rng();
    CHECK(longestIncreasing(big).size() > 1900);
    iota(big.begin(), big.end(), 0);
    CHECK(longestIncreasing(big).size() == big.size());
    string s(20000, 'a'), t(20000, 'a');
    for (char& c : s) c = 'a' + rng() % 3;
    for (char& c : t) c = 'a' + rng() % 3;
    string u = hirschberg(s, t);
    CHECK((int)u.size() == lcsLastRow(s, t).back() && isSub(u, s) && isSub(u, t));
    s.resize(5000); t.resize(5000);
    CHECK((int)longestCommon(s, t).size() == lcsLastRow(s, t).back() && editDistance(s, t) <= 5000);
}
