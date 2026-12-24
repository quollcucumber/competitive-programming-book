#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "two-sat/two_sat.hpp"

// At most one of the literals in lits is true. Adds lits.size() new variables.
void atMostOne(TwoSat& ts, const vector<int>& lits) {
    int before = -1;                        // literal "one of the earlier lits is true"
    for (int p : lits) {
        int upTo = 2 * ts.addVar();         // literal "p or an earlier one is true"
        ts.either(p ^ 1, upTo);             // p -> upTo
        if (before != -1) {
            ts.either(before ^ 1, upTo);    // before -> upTo
            ts.either(before ^ 1, p ^ 1);   // before -> not p
        }
        before = upTo;
    }
}
