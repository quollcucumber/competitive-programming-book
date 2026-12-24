#pragma once
#include <bits/stdc++.h>
using namespace std;

// A judge for "is secret >= x?" that never fixes the secret. It keeps every value that
// agrees with all replies so far, and always gives the reply that keeps more of them.
struct Adversary {
    long long lo, hi;           // values lo..hi are still possible
    int questions = 0;
    bool ask(long long x) {
        questions++;
        if (x <= lo) return true;
        if (x > hi) return false;
        long long yes = hi - x + 1, no = x - lo;
        if (yes >= no) { lo = x; return true; }
        hi = x - 1;
        return false;
    }
    // Accept a final answer only when nothing else is possible.
    bool accept(long long answer) const { return lo == hi && answer == lo; }
};
