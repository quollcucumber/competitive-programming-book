#include "constructive-invariants/rotations.hpp"
#include "constructive-invariants/two_holes.hpp"
#include "constructive-invariants/sign_flips.hpp"
#include "constructive-invariants/divisible_block.hpp"
#include "constructive-invariants/square_signs.hpp"
#include "constructive-invariants/round_robin.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
using ll = long long;

bool applyMoves(vector<int> p, const vector<array<int, 3>>& mv) {
    CHECK(mv.size() + 2 <= max<size_t>(p.size(), 2));
    for (auto [i, j, k] : mv) {
        CHECK(i != j && j != k && i != k);
        int a = p[i], b = p[j], c = p[k];
        p[j] = a, p[k] = b, p[i] = c;
    }
    return is_sorted(p.begin(), p.end());
}

void checkTiling(int R, int C, pair<int, int> a, pair<int, int> b) {
    auto g = tileWithHoles(R, C, a, b);
    map<int, vector<pair<int, int>>> cells;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) cells[g[r][c]].push_back({r, c});
    CHECK(g[a.first][a.second] == -1 && g[b.first][b.second] == -1);
    for (auto& [id, v] : cells) {
        CHECK(v.size() == 2);
        if (id != -1) CHECK(abs(v[0].first - v[1].first) + abs(v[0].second - v[1].second) == 1);
    }
}

int main() {
    mt19937_64 rng(11);
    auto R = [&](ll lo, ll hi) { return lo + (ll)(rng() % (hi - lo + 1)); };
    vector<array<int, 3>> mv;
    // rotations: reachable set by BFS from the sorted order
    for (int n = 0; n <= 7; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        set<vector<int>> seen{p};
        queue<vector<int>> q;
        q.push(p);
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) for (int k = 0; k < n; k++)
                if (i != j && j != k && i != k) {
                    auto v = u;
                    v[j] = u[i], v[k] = u[j], v[i] = u[k];
                    if (seen.insert(v).second) q.push(v);
                }
        }
        do {
            bool ok = sortByRotations(p, mv);
            CHECK(ok == (bool)seen.count(p));
            if (ok) CHECK(applyMoves(p, mv));
        } while (next_permutation(p.begin(), p.end()));
    }
    CHECK(sortByRotations({3, 0, 2, 1}, mv) && mv.size() == 2);
    CHECK((mv[0] == array<int, 3>{1, 0, 2} && mv[1] == array<int, 3>{3, 1, 2}));
    // holes: every pair of different colours
    for (int r = 2; r <= 8; r += 2) for (int c = 2; c <= 7; c++)
        for (int x = 0; x < r * c; x++) for (int y = 0; y < r * c; y++)
            if ((x / c + x % c + y / c + y % c) % 2) checkTiling(r, c, {x / c, x % c}, {y / c, y % c});
    checkTiling(1000, 999, {3, 5}, {998, 997});
    // sign flips
    for (int it = 0; it < 5000; it++) {
        int r = R(1, 6), c = R(1, 6);
        vector<vector<ll>> m(r, vector<ll>(c)), o;
        ll T = 0;
        for (auto& row : m) for (auto& x : row) x = R(-9, 9), T += abs(x);
        o = m;
        CHECK(makeSumsNonNegative(m) <= T);
        for (int i = 0; i < r; i++) CHECK(accumulate(m[i].begin(), m[i].end(), 0LL) >= 0);
        for (int j = 0; j < c; j++) {
            ll s = 0;
            for (int i = 0; i < r; i++) s += m[i][j];
            CHECK(s >= 0);
        }
        // m = o with some rows and columns flipped: try all row choices
        bool found = false;
        for (int mask = 0; mask < 1 << r && !found; mask++) {
            bool ok = true;
            for (int j = 0; j < c; j++) {
                bool plus = true, minus = true;
                for (int i = 0; i < r; i++) {
                    ll v = mask >> i & 1 ? -o[i][j] : o[i][j];
                    plus &= v == m[i][j], minus &= v == -m[i][j];
                }
                ok &= plus || minus;
            }
            found = ok;
        }
        CHECK(found);
    }
    vector<vector<ll>> ex{{1, -4}, {-2, 3}};
    CHECK(makeSumsNonNegative(ex) == 2 && ex == (vector<vector<ll>>{{1, 4}, {2, 3}}));
    vector<vector<ll>> big(300, vector<ll>(300));
    for (auto& row : big) for (auto& x : row) x = R(-100, 100);
    cerr << "flips " << makeSumsNonNegative(big) << "\n";
    // divisible block
    for (int it = 0; it < 20000; it++) {
        vector<ll> a(it % 50 == 0 ? 1 : R(1, 12));
        for (auto& x : a) x = it % 3 ? R(-20, 20) : R(-1000000000000LL, 1000000000000LL);
        auto [l, r] = divisibleBlock(a);
        CHECK(0 <= l && l < r && r <= (int)a.size());
        CHECK(accumulate(a.begin() + l, a.begin() + r, 0LL) % (ll)a.size() == 0);
    }
    CHECK(divisibleBlock({3, 4, 1, 6, 2}) == make_pair(1, 3));
    CHECK(divisibleBlock(vector<ll>(200000, 1)) == make_pair(0, 200000));
    // squares: independent optimum by a reachable-sums set
    set<ll> sums{0};
    for (int n = 0; n <= 40; n++) {
        if (n) {
            set<ll> nx;
            for (ll s : sums) nx.insert(s + n * n), nx.insert(s - n * n);
            sums = nx;
        }
        ll opt = LLONG_MAX, got = 0;
        for (ll s : sums) opt = min(opt, abs(s));
        auto s = squareSigns(n);
        for (int k = 1; k <= n; k++) { CHECK(abs(s[k]) == 1); got += (ll)s[k] * k * k; }
        CHECK(abs(got) == opt);
        if (n < 17) {
            cerr << n << ":" << opt << " [";
            for (int k = 1; k <= n; k++) cerr << (s[k] > 0 ? '+' : '-');
            cerr << "] ";
        }
    }
    ll tot = 0;
    auto s = squareSigns(1000000);
    for (int k = 1; k <= 1000000; k++) tot += (ll)s[k] * k * k;
    CHECK(tot == 0);
    // tournament
    for (int n : {2, 4, 6, 8, 10, 50, 1000}) {
        auto rounds = roundRobin(n);
        CHECK((int)rounds.size() == n - 1);
        vector<vector<char>> met(n, vector<char>(n));
        for (auto& rd : rounds) {
            CHECK((int)rd.size() == n / 2);
            vector<char> busy(n);
            for (auto [a, b] : rd) {
                CHECK(a != b && !busy[a] && !busy[b] && !met[a][b]);
                busy[a] = busy[b] = met[a][b] = met[b][a] = 1;
            }
        }
    }
}
