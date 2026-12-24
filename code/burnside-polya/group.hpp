#pragma once
#include <bits/stdc++.h>
using namespace std;

using Perm = vector<int>;  // position i moves to position g[i]

// Every permutation reachable by repeating the generators, identity included.
vector<Perm> generateGroup(const vector<Perm>& generators) {
    Perm identity(generators.at(0).size());
    iota(identity.begin(), identity.end(), 0);
    set<Perm> seen{identity};
    vector<Perm> group{identity};
    for (size_t i = 0; i < group.size(); i++) {  // group grows while we scan it
        for (const Perm& g : generators) {
            Perm next(g.size());
            for (size_t x = 0; x < g.size(); x++) next[x] = g[group[i][x]];
            if (seen.insert(next).second) group.push_back(next);
        }
    }
    return group;
}

// Lengths of the cycles of g, in increasing order.
vector<int> cycleType(const Perm& g) {
    vector<int> lengths;
    vector<bool> used(g.size(), false);
    for (int s = 0; s < (int)g.size(); s++) {
        int length = 0;
        for (int x = s; !used[x]; x = g[x]) used[x] = true, length++;
        if (length > 0) lengths.push_back(length);
    }
    sort(lengths.begin(), lengths.end());
    return lengths;
}

// Colourings of the positions up to the group. Everything must fit in 64 bits.
long long countOrbits(const vector<Perm>& group, long long colours) {
    long long sum = 0;
    for (const Perm& g : group) {
        long long fixed = 1;
        for (size_t c = cycleType(g).size(); c > 0; c--) fixed *= colours;
        sum += fixed;
    }
    return sum / (long long)group.size();
}
