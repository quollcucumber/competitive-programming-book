#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long a, b;                       // the function a * x + b
    long long at(long long x) const { return a * x + b; }
};

// Minimum of lines at the points xs (sorted, not empty, distinct).
// All values a * x + b must fit in long long and be below INF.
struct LiChao {
    static constexpr long long INF = 4e18;
    vector<long long> xs;
    vector<Line> t;                       // one line per node; {0, INF} means empty

    explicit LiChao(vector<long long> points)
        : xs(move(points)), t(4 * xs.size(), Line{0, INF}) {}

    void addLine(Line f) { insert(1, 0, xs.size(), f); }

    // f competes on the positions lo..hi-1 of xs, which belong to node x.
    void insert(int x, int lo, int hi, Line f) {
        while (true) {
            int mid = (lo + hi) / 2;
            if (f.at(xs[mid]) < t[x].at(xs[mid])) swap(f, t[x]);
            if (hi - lo == 1) return;
            // f is now the loser at mid. Where can it still win?
            if (f.at(xs[lo]) < t[x].at(xs[lo])) { x = 2 * x; hi = mid; }
            else if (f.at(xs[hi - 1]) < t[x].at(xs[hi - 1])) { x = 2 * x + 1; lo = mid; }
            else return;
        }
    }

    // i is an index into xs. Returns INF if there is no line.
    long long query(int i) const {
        long long best = INF;
        int x = 1, lo = 0, hi = xs.size();
        while (true) {
            best = min(best, t[x].at(xs[i]));
            if (hi - lo == 1) return best;
            int mid = (lo + hi) / 2;
            if (i < mid) { x = 2 * x; hi = mid; }
            else { x = 2 * x + 1; lo = mid; }
        }
    }
};
