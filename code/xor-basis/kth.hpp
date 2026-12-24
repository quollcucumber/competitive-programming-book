#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "xor-basis/xor_basis.hpp"

// The makeable values in increasing order. Index 0 is the value 0 (the empty choice).
struct OrderedXors {
    vector<long long> reduced;  // increasing; each leading bit is in one vector only

    explicit OrderedXors(XorBasis basis) {
        for (int b = 0; b < XorBasis::BITS; b++) {
            long long v = basis.vec[b];
            if (v == 0) continue;
            for (int low = b - 1; low >= 0; low--)
                if (v >> low & 1) v ^= basis.vec[low];  // vec[low] may be 0: no effect
            basis.vec[b] = v;
            reduced.push_back(v);
        }
    }
    long long count() const { return 1LL << reduced.size(); }
    long long kth(long long k) const {  // 0 <= k < count()
        long long value = 0;
        for (size_t i = 0; i < reduced.size(); i++)
            if (k >> i & 1) value ^= reduced[i];
        return value;
    }
};
