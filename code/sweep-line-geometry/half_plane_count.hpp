#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "sweep-line-geometry/angular_sort.hpp"

// The largest number of points on one side of a line through o, where points
// on the line itself count too.
int bestHalfPlane(const vector<P>& pts, P o) {
    vector<P> v;
    int same = 0;  // points equal to o are on every such line
    for (P p : pts) {
        if (p == o) same++;
        else v.push_back(p - o);
    }
    sort(v.begin(), v.end(), angleLess);
    int n = v.size(), best = 0;
    for (int i = 0, j = 0; i < n; i++) {
        j = max(j, i);
        while (j < i + n && v[i].cross(v[j % n]) >= 0) j++;
        best = max(best, j - i);  // v[i], ..., v[j-1] turn at most 180 degrees
    }
    return best + same;
}
