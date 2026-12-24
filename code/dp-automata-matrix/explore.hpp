#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "automaton.hpp"

// Builds the automaton whose states are the tables reachable from `start`.
// step(table, letter) gives the next table; good(table) says whether to accept.
template <class Table, class Step, class Good>
Automaton explore(const Table& start, int k, Step step, Good good) {
    Automaton a;
    map<Table, int> id{{start, 0}};
    vector<Table> tables{start};
    for (int s = 0; s < (int)tables.size(); s++) {
        a.accept.push_back(good(tables[s]));
        a.next.emplace_back(k);
        for (int c = 0; c < k; c++) {
            Table t = step(tables[s], c);
            auto [it, isNew] = id.insert({t, (int)tables.size()});
            if (isNew) tables.push_back(t);
            a.next[s][c] = it->second;
        }
    }
    return a;
}
