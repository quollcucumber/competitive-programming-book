#include "broken-profile-dp/domino.hpp"
#include "broken-profile-dp/kings.hpp"
#include "broken-profile-dp/single_loop.hpp"
#include "broken-profile-dp/connected_sets.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
const long long P = 1000000007;

long long bruteDomino(vector<string>& g) {
    int n = g.size(), m = g[0].size();
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (g[i][j] == '.') {
        long long r = 0;
        g[i][j] = '#';
        for (auto [a, b] : {pair{i + 1, j}, pair{i, j + 1}})
            if (a < n && b < m && g[a][b] == '.') { g[a][b] = '#'; r += bruteDomino(g); g[a][b] = '.'; }
        g[i][j] = '.';
        return r;
    }
    return 1;
}
long long bruteLoops(const vector<string>& g) {
    int n = g.size(), m = g[0].size(), total = 0, si = -1, sj = -1;
    for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) if (g[i][j] == '.') total++, si = i, sj = j;
    if (total < 4) return 0;
    vector<vector<int>> seen(n, vector<int>(m, 0));
    long long c = 0;
    function<void(int, int, int)> go = [&](int i, int j, int cnt) {
        seen[i][j] = 1;
        for (auto [a, b] : {pair{i + 1, j}, pair{i - 1, j}, pair{i, j + 1}, pair{i, j - 1}}) {
            if (a < 0 || b < 0 || a >= n || b >= m || g[a][b] != '.') continue;
            if (a == si && b == sj && cnt == total) c++;
            if (!seen[a][b]) go(a, b, cnt + 1);
        }
        seen[i][j] = 0;
    };
    go(si, sj, 1);
    return c / 2;
}

int main() {
    mt19937 rng(1);
    for (int it = 0; it < 4000; it++) {
        int n = 1 + rng() % 4, m = 1 + rng() % 4, holes = rng() % 4;
        vector<string> g(n, string(m, '.'));
        for (auto& r : g) for (auto& c : r) if (holes && (int)(rng() % 10) < holes) c = '#';
        CHECK(countDominoTilings(g, P) == bruteDomino(g));
        CHECK(countSingleLoops(g) == bruteLoops(g));
        if (n * m > 12 && it % 20) continue;
        long long kings = 0, conn = 0;
        for (int s = 0; s < 1 << (n * m); s++) {
            bool ok = true, king = true;
            int first = -1;
            for (int v = 0; v < n * m && ok; v++) if (s >> v & 1) {
                ok = g[v / m][v % m] == '.';
                first = v;
                for (int w = 0; w < v; w++) if (s >> w & 1)
                    if (abs(v / m - w / m) <= 1 && abs(v % m - w % m) <= 1) king = false;
            }
            if (!ok) continue;
            kings += king;
            if (s == 0) continue;
            int reach = 1 << first;
            while (true) {
                int next = reach;
                for (int v = 0; v < n * m; v++) if (reach >> v & 1) {
                    if (v >= m) next |= 1 << (v - m);
                    if (v + m < n * m) next |= 1 << (v + m);
                    if (v % m) next |= 1 << (v - 1);
                    if (v % m + 1 < m) next |= 1 << (v + 1);
                }
                next &= s;
                if (next == reach) break;
                reach = next;
            }
            conn += reach == s;
        }
        CHECK(kings == countKings(g, P));
        CHECK(conn == countConnectedSets(g));
    }
    auto open = [](int n, int m) { return vector<string>(n, string(m, '.')); };
    CHECK(countDominoTilings(open(8, 8), P) == 12988816);
    CHECK(countSingleLoops(open(8, 8)) == 4638576);
    cerr << countSingleLoops(open(12, 12)) << " " << countConnectedSets(open(5, 5)) << "\n";
    CHECK(countSingleLoops(open(12, 12)) == 1076226888605605706LL);
    CHECK(countSingleLoops(open(11, 11)) == 0);
    CHECK(countConnectedSets(open(4, 4)) == 11506);
    CHECK(countConnectedSets(open(5, 5)) == 2301877);
    countConnectedSets(open(7, 9));
    countDominoTilings(open(100, 16), P);
    countKings(open(100, 14), P);
}
