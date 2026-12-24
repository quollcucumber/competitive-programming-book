#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "automaton.hpp"

// Merges states that accept exactly the same continuations. Keeps start state 0.
// At most `states` rounds of O(states * k * log states).
Automaton mergeStates(const Automaton& a) {
    int m = a.next.size(), k = a.next[0].size(), groups = 0;
    vector<int> group(a.accept.begin(), a.accept.end());
    while (true) {
        map<vector<int>, int> id;               // own group, then groups after each letter
        vector<int> refined(m);
        for (int s = 0; s < m; s++) {
            vector<int> key{group[s]};
            for (int to : a.next[s]) key.push_back(group[to]);
            refined[s] = id.insert({key, (int)id.size()}).first->second;
        }
        group = refined;
        if ((int)id.size() == groups) break;    // nothing was split
        groups = id.size();
    }
    Automaton b{vector<vector<int>>(groups, vector<int>(k)), vector<bool>(groups)};
    for (int s = 0; s < m; s++) {
        b.accept[group[s]] = a.accept[s];
        for (int c = 0; c < k; c++) b.next[group[s]][c] = group[a.next[s][c]];
    }
    return b;
}
