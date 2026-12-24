#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "scc/tarjan.hpp"

// Literals: 2*i means "variable i is true", 2*i+1 means "variable i is false".
// So p ^ 1 is the opposite of literal p.
struct TwoSat {
    vector<vector<int>> implies;  // implies[p]: literals forced by p
    vector<char> value;           // filled in by solve()

    TwoSat(int vars = 0) : implies(2 * vars) {}
    int addVar() {                // returns the index of the new variable
        implies.resize(implies.size() + 2);
        return implies.size() / 2 - 1;
    }
    void either(int p, int q) {   // clause: p or q (p == q forces p)
        implies[p ^ 1].push_back(q);
        implies[q ^ 1].push_back(p);
    }
    bool solve() {
        SCC s(implies);
        value.assign(implies.size() / 2, 0);
        for (int i = 0; i < (int)value.size(); i++) {
            if (s.comp[2 * i] == s.comp[2 * i + 1]) return false;
            value[i] = s.comp[2 * i] > s.comp[2 * i + 1];  // the later one is true
        }
        return true;
    }
};
