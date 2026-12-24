#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Mover {
    long long a, v;                       // slope and current value
    Mover operator+(const Mover& o) const { return {a + o.a, v + o.v}; }
};
const long long NEVER = LLONG_MAX;

// Returns the larger of f and g now (on a tie, the steeper one). Lowers wait to the
// smallest whole number of time units after which the other one takes over.
inline Mover duel(Mover f, Mover g, long long& wait) {
    if (g.v > f.v || (g.v == f.v && g.a > f.a)) swap(f, g);
    if (g.a > f.a) wait = min(wait, (f.v - g.v + g.a - f.a - 1) / (g.a - f.a));
    return f;
}
