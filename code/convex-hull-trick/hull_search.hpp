#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "convex-hull-trick/monotone_hull.hpp"

// Slopes added in non-increasing order, but queries at any x in any order.
struct HullSearch : HullDeque {
    long long queryAny(long long x) const {   // needs at least one line
        int lo = 0, hi = (int)hull.size() - 1;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hull[mid + 1].at(x) <= hull[mid].at(x)) lo = mid + 1;
            else hi = mid;                    // mid beats mid+1, so also all later ones
        }
        return hull[lo].at(x);
    }
};
