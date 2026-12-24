#pragma once
#include <bits/stdc++.h>
using namespace std;

// The point with the smallest total distance to all given points (n >= 1). The step starts
// at `step`, which should be about as large as the picture, and shrinks down to eps.
pair<double, double> medianPoint(const vector<pair<double, double>>& p,
                                 double step, double eps = 1e-7) {
    auto cost = [&](double x, double y) {
        double s = 0;
        for (auto [a, b] : p) s += hypot(x - a, y - b);
        return s;
    };
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    auto [x, y] = p[0];
    double best = cost(x, y);
    while (step > eps) {
        bool moved = false;
        for (int k = 0; k < 30 && !moved; k++) {
            double angle = rng() * (2 * M_PI / 4294967296.0);
            double nx = x + step * cos(angle), ny = y + step * sin(angle), c = cost(nx, ny);
            if (c < best) best = c, x = nx, y = ny, moved = true;
        }
        if (!moved) step *= 0.7;
    }
    return {x, y};
}
