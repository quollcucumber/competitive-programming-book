#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "max_fenwick.hpp"

struct Drop { long long time, place, value; };

// Drops land on a line. We move at speed at most 1, start anywhere before the first
// drop, and catch a drop by being at its place at its time. Largest total value.
long long bestCatch(const vector<Drop>& drops) {
    vector<array<long long, 3>> p;       // {time - place, time + place, value}
    vector<long long> vs;
    for (auto& d : drops) {
        p.push_back({d.time - d.place, d.time + d.place, d.value});
        vs.push_back(d.time + d.place);
    }
    sort(p.begin(), p.end());                            // ties: smaller second key first
    sort(vs.begin(), vs.end());
    vs.erase(unique(vs.begin(), vs.end()), vs.end());
    MaxFenwick f(vs.size());
    long long answer = 0;
    for (auto [u, v, value] : p) {
        int r = lower_bound(vs.begin(), vs.end(), v) - vs.begin();
        long long here = value + max(0LL, f.best(r + 1));   // equality is allowed
        f.raise(r, here);
        answer = max(answer, here);
    }
    return answer;
}
