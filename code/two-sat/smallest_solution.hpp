#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "two-sat/two_sat.hpp"

// Lexicographically smallest solution (false < true, variable 0 first), or an empty
// vector if there is none. O(V * (V + C)) for V variables and C clauses, V >= 1.
vector<char> smallestSolution(const TwoSat& ts) {
    int lits = ts.implies.size();
    vector<char> isTrue(lits, 0);
    vector<int> chosen;
    auto assume = [&](int start) {  // set start and everything it forces
        chosen = {start};
        isTrue[start] = 1;
        for (int i = 0; i < (int)chosen.size(); i++) {
            for (int q : ts.implies[chosen[i]]) {
                if (isTrue[q ^ 1]) return false;
                if (!isTrue[q]) isTrue[q] = 1, chosen.push_back(q);
            }
        }
        return true;
    };
    for (int i = 0; 2 * i < lits; i++) {
        if (isTrue[2 * i] || isTrue[2 * i + 1]) continue;
        if (assume(2 * i + 1)) continue;             // false works
        for (int p : chosen) isTrue[p] = 0;          // undo, then try true
        if (!assume(2 * i)) return {};
    }
    vector<char> value(lits / 2);
    for (int i = 0; 2 * i < lits; i++) value[i] = isTrue[2 * i];
    return value;
}
