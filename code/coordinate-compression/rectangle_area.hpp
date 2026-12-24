#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Rect { long long x1, y1, x2, y2; };     // x1 <= x < x2 and y1 <= y < y2

// Area covered by at least one rectangle, in O(n^2) time and O(n) memory.
long long unionArea(const vector<Rect>& rects) {
    vector<long long> ys;
    vector<array<long long, 4>> events;        // (x, change, y1, y2)
    for (auto& r : rects) {
        ys.push_back(r.y1);
        ys.push_back(r.y2);
        events.push_back({r.x1, +1, r.y1, r.y2});
        events.push_back({r.x2, -1, r.y1, r.y2});
    }
    sort(events.begin(), events.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());

    vector<int> cover(ys.size(), 0);           // cover[i] belongs to ys[i]..ys[i+1]
    long long covered = 0, area = 0, lastX = 0;
    for (auto [x, change, y1, y2] : events) {
        area += covered * (x - lastX);         // the strip between the two events
        lastX = x;
        int i = lower_bound(ys.begin(), ys.end(), y1) - ys.begin();
        for (; ys[i] < y2; i++) {
            if (change == +1 && cover[i] == 0) covered += ys[i + 1] - ys[i];
            cover[i] += change;
            if (change == -1 && cover[i] == 0) covered -= ys[i + 1] - ys[i];
        }
    }
    return area;
}
