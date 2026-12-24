#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "burnside-polya/group.hpp"

// Orbits of colourings that use colour c exactly count[c] times. The counts must add up
// to the number of positions. Everything must fit in 64 bits.
long long countOrbitsWithCounts(const vector<Perm>& group, const vector<int>& count) {
    // Mixed radix: the state (r_0, r_1, ...) of places still free for each colour.
    int states = 1;
    vector<int> weight;
    for (int c : count) weight.push_back(states), states *= c + 1;
    long long sum = 0;
    for (const Perm& g : group) {
        vector<long long> ways(states, 0);
        ways[states - 1] = 1;  // nothing placed yet
        for (int length : cycleType(g)) {
            vector<long long> next(states, 0);
            for (int s = 0; s < states; s++) {
                if (ways[s] == 0) continue;
                for (size_t c = 0; c < count.size(); c++) {
                    int free = s / weight[c] % (count[c] + 1);
                    if (free >= length) next[s - length * weight[c]] += ways[s];
                }
            }
            ways = next;
        }
        sum += ways[0];
    }
    return sum / (long long)group.size();
}
