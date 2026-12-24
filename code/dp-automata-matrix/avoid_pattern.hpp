#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "automaton.hpp"

// Accepts the words over 0..k-1 that do not contain p as a block. p must not be empty.
// State = length of the longest prefix of p that ends the word; state |p| is final.
Automaton avoidPattern(const vector<int>& p, int k) {
    int m = p.size();
    Automaton a{vector<vector<int>>(m + 1, vector<int>(k, 0)), vector<bool>(m + 1, true)};
    int border = 0;                         // state after reading p[1..s-1]
    for (int s = 0; s < m; s++) {
        if (s > 0) a.next[s] = a.next[border];      // on a mismatch act like the border
        a.next[s][p[s]] = s + 1;
        if (s > 0) border = a.next[border][p[s]];
    }
    a.next[m].assign(k, m);                 // once p has appeared, it stays
    a.accept[m] = false;
    return a;
}
