#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "explore.hpp"

// Letter c stands for the number value[c]. Accepts sequences in which every block of
// consecutive elements has sum at most K (K >= 0; the empty block has sum 0).
Automaton blocksAtMost(const vector<int>& value, int K) {
    auto step = [=](int best, int c) {              // best = largest sum of a suffix
        return best > K ? K + 1 : min(K + 1, max(0, best + value[c]));
    };
    return explore(0, value.size(), step, [=](int best) { return best <= K; });
}

// Accepts sequences in which some of the elements add up to exactly T (0 <= T <= 30).
// All value[c] must be positive.
Automaton canReach(const vector<int>& value, int T) {
    long long full = (2LL << T) - 1;
    auto step = [=](long long sums, int c) {        // bit s: the sum s can be formed
        return value[c] > T ? sums : (sums | sums << value[c]) & full;
    };
    return explore(1LL, value.size(), step, [=](long long s) { return s >> T & 1; });
}
