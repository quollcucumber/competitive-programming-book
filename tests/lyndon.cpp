#include "lyndon/duval.hpp"
#include "lyndon/min_rotation.hpp"
#include "lyndon/runs.hpp"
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

bool lyndon(const string& w) {
    for (size_t i = 1; i < w.size(); i++) if (w.substr(i) <= w) return false;
    return !w.empty();
}

int main() {
    for (int it = 0; it < 30000; it++) {
        string s = it == 0 ? "" : it == 1 ? "a" : smallCase(18);
        int n = s.size();
        auto ends = lyndonFactors(s);
        int from = 0;
        string prev;
        for (int e : ends) {
            string w = s.substr(from, e - from);
            CHECK(lyndon(w));
            CHECK(from == 0 || prev >= w);
            prev = w, from = e;
        }
        CHECK(from == n);
        int best = 0;
        for (int i = 1; i < n; i++)
            if (s.substr(i) + s.substr(0, i) < s.substr(best) + s.substr(0, best)) best = i;
        CHECK(minimalRotation(s) == best);
        if (n) {                             // the same answer from the factors of ss
            int last = 0, at = 0;
            string prevW;
            for (int e : lyndonFactors(s + s)) {
                string w = (s + s).substr(at, e - at);
                if (w != prevW && at < n) last = at;
                prevW = w, at = e;
            }
            CHECK(last == best);
        }
        if (n) {
            set<array<int, 3>> want, got;
            for (int l = 0; l < n; l++) for (int r = l + 2; r <= n; r++) {
                auto minPeriod = [&](int x, int y) {
                    for (int p = 1;; p++) {
                        bool ok = true;
                        for (int i = x; i + p < y; i++) ok &= s[i] == s[i + p];
                        if (ok) return p;
                    }
                };
                int p = minPeriod(l, r);
                if (2 * p > r - l) continue;
                if (l > 0 && s[l - 1] == s[l - 1 + p]) continue;
                if (r < n && s[r] == s[r - p]) continue;
                want.insert({l, r, p});
            }
            auto runs = findRuns(s);
            for (auto& x : runs) got.insert({x.l, x.r, x.p});
            CHECK(got == want && got.size() == runs.size());
            CHECK((int)runs.size() < n);
        }
    }
    string a = "a", b = "ab";
    while (b.size() < 1000000) { string c = b + a; a = b; b = c; }
    b.resize(1000000);
    for (string s : {string(1000000, 'a'), randomString(1000000, 2), b}) {
        auto t0 = clock();
        lyndonFactors(s);
        minimalRotation(s);
        auto t1 = clock();
        s.resize(300000);
        auto runs = findRuns(s);
        cout << double(t1 - t0) / CLOCKS_PER_SEC << " s, runs(3e5) " << runs.size() << " "
             << double(clock() - t1) / CLOCKS_PER_SEC << " s\n";
    }
}
