#pragma once
#include <bits/stdc++.h>
using namespace std;

// A short closed tour through all points, n >= 1. Returns the order of the points.
// Runs for `seconds`. The temperature falls from hot to cold (both > 0).
vector<int> annealTour(const vector<pair<double, double>>& p, double seconds,
                       double hot, double cold) {
    int n = p.size();
    vector<int> t(n);
    iota(t.begin(), t.end(), 0);
    if (n <= 3) return t;  // all tours are the same
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    auto random01 = [&] { return rng() / 4294967296.0; };
    auto dist = [&](int a, int b) {
        return hypot(p[a].first - p[b].first, p[a].second - p[b].second);
    };
    double cur = 0;
    for (int i = 0; i < n; i++) cur += dist(t[i], t[(i + 1) % n]);
    double best = cur, T = hot;
    vector<int> bestTour = t;
    auto start = chrono::steady_clock::now();
    for (long long it = 0;; it++) {
        if (it % 256 == 0) {  // reading the clock is slow
            chrono::duration<double> used = chrono::steady_clock::now() - start;
            double x = used.count() / seconds;  // from 0 to 1
            if (x >= 1) return bestTour;
            T = hot * pow(cold / hot, x);
        }
        int i = rng() % n, j = rng() % n;  // the move: reverse t[i..j]
        if (i > j) swap(i, j);
        if (i == j || (i == 0 && j == n - 1)) continue;
        int a = t[(i + n - 1) % n], b = t[i], c = t[j], d = t[(j + 1) % n];
        double change = dist(a, c) + dist(b, d) - dist(a, b) - dist(c, d);
        if (change <= 0 || random01() < exp(-change / T)) {
            reverse(t.begin() + i, t.begin() + j + 1);
            cur += change;
            if (cur < best - 1e-9) best = cur, bestTour = t;
        }
    }
}
