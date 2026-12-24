#include "heuristics/shrinking_step.hpp"
#include "heuristics/annealing.hpp"
#include "heuristics/beam_search.hpp"
#include "heuristics/astar.hpp"
#include "heuristics/idastar.hpp"
#define CHECK(c) do { if (!(c)) { cerr << "failed line " << __LINE__ << "\n"; exit(1); } } while (0)
double now() { return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
mt19937 rng(5);
using Pts = vector<pair<double, double>>;
double tourLength(const Pts& p, const vector<int>& t) {
    double s = 0;
    for (size_t i = 0; i < t.size(); i++) {
        auto [a, b] = p[t[i]]; auto [c, d] = p[t[(i + 1) % t.size()]];
        s += hypot(a - c, b - d);
    }
    return s;
}
int main() {
    for (int it = 0; it < 3000; it++) {
        int n = rng() % 7 + 1;
        Pts p(n);
        for (auto& [x, y] : p) x = int(rng() % 11), y = int(rng() % 11);
        auto cost = [&](double x, double y) { double s = 0; for (auto [a, b] : p) s += hypot(x - a, y - b); return s; };
        auto inner = [&](double x) {
            double l = 0, r = 10;
            for (int k = 0; k < 45; k++) { double a = l + (r - l) * .45, b = l + (r - l) * .55; if (cost(x, a) < cost(x, b)) r = b; else l = a; }
            return cost(x, l);
        };
        double l = 0, r = 10;
        for (int k = 0; k < 45; k++) { double a = l + (r - l) * .45, b = l + (r - l) * .55; if (inner(a) < inner(b)) r = b; else l = a; }
        auto [x, y] = medianPoint(p, 10);
        CHECK(abs(cost(x, y) - inner(l)) < 1e-4);
    }
    for (int it = 0; it < 1500; it++) {
        int n = rng() % 7 + 1;
        Pts p(n);
        for (auto& [x, y] : p) x = int(rng() % 11), y = int(rng() % 11);
        vector<int> q(n);
        iota(q.begin(), q.end(), 0);
        double best = 1e9;
        do best = min(best, tourLength(p, q)); while (next_permutation(q.begin(), q.end()));
        auto t = annealTour(p, 0.003, 10, 0.1);
        CHECK(is_permutation(t.begin(), t.end(), q.begin()));
        CHECK(tourLength(p, t) < best + 1e-6);
    }
    {   // 1000 random points: annealing must beat repeated improvement without temperature
        Pts p(1000);
        for (auto& [x, y] : p) x = rng() % 1000, y = rng() % 1000;
        double cold = tourLength(p, annealTour(p, 2, 1e-9, 1e-9)), good = tourLength(p, annealTour(p, 2, 100, 1));
        cerr << "tour: climbing " << cold << " annealing " << good << "\n";
        CHECK(good < cold && good < 27000);
    }
    for (int it = 0; it < 4000; it++) {
        int n = rng() % 7;
        vector<Job> j(n);
        for (auto& x : j) x = {int(rng() % 6 + 1), int(rng() % 15), int(rng() % 5)};
        vector<int> q(n);
        iota(q.begin(), q.end(), 0);
        auto cost = [&](const vector<int>& o) { long long t = 0, c = 0; for (int i : o) { t += j[i].length; c += max(0LL, t - j[i].due) * j[i].weight; } return c; };
        auto all = q;
        long long best = LLONG_MAX;
        do best = min(best, cost(q)); while (next_permutation(q.begin(), q.end()));
        auto [c, o] = beamSchedule(j, 64);
        CHECK(is_permutation(o.begin(), o.end(), all.begin()) && c == best && cost(o) == c);
        auto [c1, o1] = beamSchedule(j, 1);
        CHECK(is_permutation(o1.begin(), o1.end(), all.begin()) && cost(o1) == c1 && c1 >= best);
    }
    {
        vector<Job> j{{3, 4, 2}, {2, 2, 1}, {4, 5, 3}};
        cerr << "beam example";
        for (int w : {1, 2, 3}) { auto [c, o] = beamSchedule(j, w); cerr << " w" << w << "=" << c << ":"; for (int x : o) cerr << x; }
        cerr << "\n";
        vector<Job> big(60);
        for (auto& x : big) x = {int(rng() % 50 + 1), int(rng() % 1500), int(rng() % 10 + 1)};
        double t = now();
        for (int w : {1, 10, 100, 1000, 5000}) cerr << w << " -> " << beamSchedule(big, w).first << "\n";
        cerr << "beam " << now() - t << "\n";
    }
    auto bfs = [&](const vector<string>& g, int s, int e) {
        int h = g.size(), w = g[0].size();
        vector<int> d(h * w, -1), q{s};
        d[s] = 0;
        for (size_t i = 0; i < q.size(); i++) for (int k = 0; k < 4; k++) {
            int r = q[i] / w + "1102"[k] - '1', c = q[i] % w + "2011"[k] - '1';
            if (r < 0 || c < 0 || r >= h || c >= w || g[r][c] == '#' || d[r * w + c] >= 0) continue;
            d[r * w + c] = d[q[i]] + 1; q.push_back(r * w + c);
        }
        return d[e];
    };
    int vis;
    for (int it = 0; it < 30000; it++) {
        int h = rng() % 6 + 1, w = rng() % 6 + 1;
        vector<string> g(h, string(w, '.'));
        for (auto& r : g) for (char& c : r) if (rng() % 3 == 0) c = '#';
        int s = rng() % (h * w), e = rng() % (h * w);
        g[s / w][s % w] = g[e / w][e % w] = '.';
        CHECK(aStar(g, s, e, vis) == bfs(g, s, e));
    }
    {
        int n = 1500;
        vector<string> g(n, string(n, '.'));
        for (auto& r : g) for (char& c : r) if (rng() % 5 == 0) c = '#';
        int s = 700 * n + 300, e = 750 * n + 1200;
        g[700][300] = g[750][1200] = '.';
        double t = now();
        CHECK(aStar(g, s, e, vis) == bfs(g, s, e));
        cerr << "A* visited " << vis << " of " << n * n << " dist " << bfs(g, s, e) << " " << now() - t << "\n";
    }
    {   // all 181440 solvable 3 x 3 boards: distances by BFS from the solved board
        vector<int> goal{1, 2, 3, 4, 5, 6, 7, 8, 0};
        map<vector<int>, int> d{{goal, 0}};
        vector<vector<int>> q{goal};
        auto moves = [](const vector<int>& b, int W) {
            vector<vector<int>> r;
            int g = find(b.begin(), b.end(), 0) - b.begin();
            for (int c = 0; c < W * W; c++) if (abs(c / W - g / W) + abs(c % W - g % W) == 1) { auto x = b; swap(x[c], x[g]); r.push_back(x); }
            return r;
        };
        for (size_t i = 0; i < q.size(); i++) for (auto& x : moves(q[i], 3)) if (!d.count(x)) d[x] = d[q[i]] + 1, q.push_back(x);
        CHECK(q.size() == 181440);
        SlidingPuzzle z;
        auto valid = [](int W, vector<int> b, const string& s) {
            for (char c : s) {
                int g = find(b.begin(), b.end(), 0) - b.begin(), to = g + (c == 'L' ? -1 : c == 'R' ? 1 : c == 'U' ? -W : W);
                if (to < 0 || to >= W * W || (c == 'L' && g % W == 0) || (c == 'R' && g % W == W - 1)) return false;
                swap(b[g], b[to]);
            }
            for (int i = 0; i < W * W - 1; i++) if (b[i] != i + 1) return false;
            return true;
        };
        CHECK(z.solve(3, goal) == "");
        for (int it = 0; it < 4000; it++) {
            auto& b = it ? q[rng() % q.size()] : q.back();
            string s = z.solve(3, b);
            CHECK((int)s.size() == d[b] && valid(3, b, s));
        }
        double t = now(), worst = 0;
        for (int it = 0; it < 10; it++) {
            vector<int> b(16);
            iota(b.begin(), b.end(), 1); b[15] = 0;
            for (int k = 0; k < 200; k++) { auto m = moves(b, 4); b = m[rng() % m.size()]; }
            double u = now();
            string s = z.solve(4, b);
            CHECK(valid(4, b, s) && s.size() <= 200);
            worst = max(worst, now() - u);
        }
        cerr << "IDA* " << now() - t << " worst " << worst << "\n";
    }
}
