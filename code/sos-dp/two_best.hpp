#pragma once
#include <bits/stdc++.h>
using namespace std;

// best[S] = the two different subsets T of S with the largest values, largest first.
// An entry is {value, T}. A missing entry is {LLONG_MIN, -1}.
using Entry = pair<long long, int>;
vector<array<Entry, 2>> twoBestSubsets(const vector<long long>& value) {
    int size = value.size();                          // must be a power of two
    const Entry none = {LLONG_MIN, -1};
    vector<array<Entry, 2>> best(size);
    for (int S = 0; S < size; S++) best[S] = {Entry{value[S], S}, none};
    for (int bit = 1; bit < size; bit *= 2)
        for (int S = 0; S < size; S++) {
            if (!(S & bit)) continue;
            for (Entry e : best[S ^ bit]) {           // merge two sorted pairs
                if (e > best[S][0]) swap(e, best[S][0]);
                if (e > best[S][1]) swap(e, best[S][1]);
            }
        }
    return best;
}
