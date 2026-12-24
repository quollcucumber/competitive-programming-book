#include "coordinate-compression/compress.hpp"
#include "coordinate-compression/max_overlap.hpp"
#include "coordinate-compression/interval_union.hpp"
#include "coordinate-compression/cheapest_open.hpp"
#include "coordinate-compression/rectangle_area.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
mt19937 rng(1);
int rnd(int a, int b) { return a + (int)(rng() % (b - a + 1)); }
using P = pair<long long, long long>;
P seg(int a, int b) { int l = rnd(a, b - 1); return {l, rnd(l + 1, b)}; }

int main() {
    for (int it = 0; it < 20000; it++) {
        int n = rnd(0, 7), M = rnd(1, 12);
        vector<long long> a(n);
        for (auto& x : a) x = rnd(-5, 5) * 100000000000000000LL;
        Compressor c(a);
        CHECK(c.size() == (int)set<long long>(a.begin(), a.end()).size());
        for (long long x = -6; x <= 6; x++) {
            set<long long> less;
            for (long long y : a) if (y < x * 100000000000000000LL) less.insert(y);
            CHECK(c.rank(x * 100000000000000000LL) == (int)less.size());
        }
        for (long long x : a) CHECK(c.values[c.rank(x)] == x);

        vector<P> v(n);
        vector<Offer> offers;
        vector<int> cnt(2 * M + 1, 0);         // unit cells -M..M-1
        vector<long long> cheap(2 * M + 1, -1);
        for (auto& s : v) {
            s = seg(-M, M);
            long long price = rnd(0, 5);
            offers.push_back({s.first, s.second, price});
            for (int x = s.first; x < s.second; x++) {
                cnt[x + M]++;
                auto& b = cheap[x + M];
                if (b < 0 || price < b) b = price;
            }
        }
        CHECK(maxOverlap(v) == *max_element(cnt.begin(), cnt.end()));
        CHECK(unionLength(v) == 2 * M + 1 - count(cnt.begin(), cnt.end(), 0));
        vector<P> want;
        for (int x = -M; x < M; x++) if (cnt[x + M]) {
            if (!want.empty() && want.back().second == x) want.back().second++;
            else want.push_back({x, x + 1});
        }
        CHECK(intervalUnion(v) == want);
        vector<long long> t(rnd(0, 8));
        for (auto& x : t) x = rnd(-M, M);
        auto got = cheapestAt(offers, t);
        for (size_t i = 0; i < t.size(); i++) CHECK(got[i] == cheap[t[i] + M]);

        vector<Rect> r;
        bool grid[24][24] = {};
        for (int i = 0; i < n; i++) {
            auto [x1, x2] = seg(-M, M);
            auto [y1, y2] = seg(-M, M);
            r.push_back({x1, y1, x2, y2});
            for (int x = x1; x < x2; x++) for (int y = y1; y < y2; y++) grid[x + M][y + M] = true;
        }
        long long area = 0;
        for (auto& row : grid) for (bool b : row) area += b;
        CHECK(unionArea(r) == area);
    }
    // the examples from the chapter
    Compressor c({500, -7, 1000000000, 500, 42});
    CHECK(c.values == (vector<long long>{-7, 42, 500, 1000000000}) && c.rank(500) == 2);
    vector<P> ex = {{1, 5}, {2, 4}, {4, 7}, {3, 6}, {8, 9}};
    CHECK(maxOverlap(ex) == 3);
    CHECK(intervalUnion(ex) == (vector<P>{{1, 7}, {8, 9}}) && unionLength(ex) == 7);
    CHECK(cheapestAt({{1, 6, 5}, {2, 4, 3}, {3, 9, 7}}, {7, 3, 4, 0}) == (vector<long long>{7, 3, 5, -1}));
    CHECK(unionArea({{1, 1, 5, 4}, {3, 2, 8, 6}, {4, 0, 7, 3}}) == 33);
    CHECK(unionArea({{-1000000000, -1000000000, 1000000000, 1000000000}}) == 4000000000000000000LL);

    auto t0 = chrono::steady_clock::now();
    int n = 200000;
    vector<P> v(n);
    vector<Offer> offers;
    vector<long long> t(n);
    for (int i = 0; i < n; i++) {
        v[i] = seg(-1000000000, 1000000000 - rnd(0, 9));
        offers.push_back({v[i].first, v[i].second, rnd(0, 1000000000)});
        t[i] = rnd(-1000000000, 1000000000);
    }
    CHECK(maxOverlap(v) > 0 && unionLength(v) <= 2000000000LL);
    cheapestAt(offers, t);
    Compressor big(t);
    CHECK(big.values[big.rank(t[7])] == t[7]);
    double s1 = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    vector<Rect> r;
    for (int i = 0; i < 5000; i++) r.push_back({i, i, 20000 - i, 20000 - i});
    CHECK(unionArea(r) == 400000000LL);
    double s2 = chrono::duration<double>(chrono::steady_clock::now() - t0).count();
    cerr << s1 << "s " << s2 << "s\n";
    CHECK(s2 < 5);
}
