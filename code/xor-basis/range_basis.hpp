#pragma once
#include <bits/stdc++.h>
using namespace std;

// Answers "which xors can be made from a[l..r]?" for any l, r (0-based, inclusive).
struct RangeXorBasis {
    static const int BITS = 30;  // values are in [0, 2^BITS)
    struct Snapshot {
        array<int, BITS> vec{}, pos{};  // pos[b] = position paired with vec[b]
    };
    vector<Snapshot> at;  // at[r] describes the prefix a[0..r]

    explicit RangeXorBasis(const vector<int>& a) {
        Snapshot cur;
        for (int i = 0; i < (int)a.size(); i++) {
            int x = a[i], p = i;
            for (int b = BITS - 1; b >= 0 && x; b--) {
                if (!(x >> b & 1)) continue;
                if (cur.vec[b] == 0) {
                    cur.vec[b] = x, cur.pos[b] = p;
                    break;
                }
                // Keep the later position in the basis and carry the earlier one down.
                if (cur.pos[b] < p) swap(cur.vec[b], x), swap(cur.pos[b], p);
                x ^= cur.vec[b];
            }
            at.push_back(cur);
        }
    }
    int maxXor(int l, int r) const {
        int best = 0;
        for (int b = BITS - 1; b >= 0; b--)
            if (at[r].vec[b] && at[r].pos[b] >= l) best = max(best, best ^ at[r].vec[b]);
        return best;
    }
};
