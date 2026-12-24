#pragma once
#include <bits/stdc++.h>
using namespace std;

using Point = pair<long long, long long>;

long long dist2(Point a, Point b) {
    long long dx = a.first - b.first, dy = a.second - b.second;
    return dx * dx + dy * dy;
}

// p[lo..hi) is sorted by x on entry and sorted by y on return.
// Lowers best to the smallest squared distance inside, if that is smaller.
void closestRec(vector<Point>& p, int lo, int hi, long long& best) {
    if (hi - lo <= 1) return;
    int mid = (lo + hi) / 2;
    long long midX = p[mid].first;  // read it before the recursion reorders p
    closestRec(p, lo, mid, best);
    closestRec(p, mid, hi, best);
    auto byY = [](Point a, Point b) { return a.second < b.second; };
    inplace_merge(p.begin() + lo, p.begin() + mid, p.begin() + hi, byY);
    vector<Point> strip;            // points near the dividing line, by increasing y
    for (int i = lo; i < hi; i++) {
        long long dx = p[i].first - midX;
        if (dx * dx >= best) continue;
        for (int j = (int)strip.size() - 1; j >= 0; j--) {
            long long dy = p[i].second - strip[j].second;
            if (dy * dy >= best) break;
            best = min(best, dist2(p[i], strip[j]));
        }
        strip.push_back(p[i]);
    }
}

// Squared distance of the closest two points. Needs n >= 2 and |coordinates| <= 10^9.
long long closestPair(vector<Point> p) {
    sort(p.begin(), p.end());
    long long best = LLONG_MAX;
    closestRec(p, 0, p.size(), best);
    return best;
}
