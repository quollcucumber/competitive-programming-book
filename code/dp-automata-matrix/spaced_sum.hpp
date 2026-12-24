#pragma once
#include <bits/stdc++.h>
using namespace std;

// Largest sum of elements with no two neighbours chosen (0 if none), with point changes.
// Node matrix t[v][x][y]: best over its segment, x = 1 if the element before the segment
// is taken, y = 1 if the last element of the segment is taken.
struct SpacedSum {
    static constexpr long long NONE = -2e18;
    using M = array<array<long long, 2>, 2>;
    int size = 1;
    vector<M> t;
    static M leaf(long long x) { return {{{0, x}, {0, NONE}}}; }
    static M join(const M& a, const M& b) {         // matrix product with (max, +)
        M c;
        for (int x = 0; x < 2; x++) for (int y = 0; y < 2; y++)
            c[x][y] = max({a[x][0] + b[0][y], a[x][1] + b[1][y], NONE});
        return c;
    }
    SpacedSum(const vector<long long>& a) {
        while (size < (int)a.size()) size *= 2;
        t.assign(2 * size, leaf(0));                // padding with zeros changes nothing
        for (int i = 0; i < (int)a.size(); i++) t[size + i] = leaf(a[i]);
        for (int v = size - 1; v > 0; v--) t[v] = join(t[2 * v], t[2 * v + 1]);
    }
    void change(int i, long long x) {
        int v = size + i;
        t[v] = leaf(x);
        while (v /= 2) t[v] = join(t[2 * v], t[2 * v + 1]);
    }
    long long best() const { return max(t[1][0][0], t[1][0][1]); }
};
