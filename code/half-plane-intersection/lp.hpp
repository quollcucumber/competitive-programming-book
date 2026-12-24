#pragma once
#include <bits/stdc++.h>
using namespace std;

using ld = long double;
struct Row { ld a, b, c; };                     // the constraint a*x + b*y + c >= 0

// Maximises gx*x + gy*y under the constraints and |x|, |y| <= M. Expected O(n).
// Returns nothing if no point satisfies them all. Needs (a, b) != (0, 0).
optional<pair<ld, ld>> solveLP(vector<Row> rows, ld gx, ld gy, ld M) {
    const ld eps = 1e-10L;                      // a distance
    static mt19937 rng(20240607);
    shuffle(rows.begin(), rows.end(), rng);
    rows.insert(rows.begin(), {{1, 0, M}, {0, 1, M}, {-1, 0, M}, {0, -1, M}});
    ld x = gx >= 0 ? M : -M, y = gy >= 0 ? M : -M;         // best corner of the box
    for (size_t i = 4; i < rows.size(); i++) {
        auto& [a, b, c] = rows[i];
        ld len = hypotl(a, b);
        a /= len, b /= len, c /= len;
        if (a * x + b * y + c >= -eps) continue;           // the old optimum survives
        ld px = -a * c, py = -b * c, dx = -b, dy = a;      // border: p + t * d
        ld lo = -4 * M, hi = 4 * M;                        // allowed range of t
        for (size_t j = 0; j < i; j++) {
            auto [e, f, g] = rows[j];
            ld slope = e * dx + f * dy, value = e * px + f * py + g;
            if (fabsl(slope) < 1e-14L) {                   // parallel borders
                if (value < -eps) return nullopt;
            } else if (slope > 0) lo = max(lo, -value / slope);
            else hi = min(hi, -value / slope);
        }
        if (lo > hi + eps) return nullopt;
        ld t = gx * dx + gy * dy >= 0 ? hi : lo;
        x = px + t * dx, y = py + t * dy;
    }
    return pair{x, y};
}
