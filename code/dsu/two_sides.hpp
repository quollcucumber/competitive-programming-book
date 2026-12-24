#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "dsu/dsu.hpp"

// Every element 0..n-1 is on one of two sides. Facts say "same side" or "other side".
// Node v stands for "v is on side A", node v + n for "v is on side B".
struct TwoSides {
    int n;
    DSU d;

    explicit TwoSides(int n) : n(n), d(2 * n) {}
    // differ = 0: a and b are on the same side; differ = 1: on different sides.
    // Returns false and changes nothing if this contradicts what is known.
    bool tell(int a, int b, int differ) {
        if (known(a, b) == 1 - differ) return false;
        d.unite(a, differ ? b + n : b);
        d.unite(a + n, differ ? b : b + n);
        return true;
    }
    int known(int a, int b) {  // 0 = same side, 1 = different sides, -1 = not known
        if (d.same(a, b)) return 0;
        if (d.same(a, b + n)) return 1;
        return -1;
    }
};
