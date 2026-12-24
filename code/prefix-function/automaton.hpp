#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "prefix-function/prefix_function.hpp"

// go[k][c] = new state after reading letter c in state k. States are 0..m.
vector<array<int, 26>> buildAutomaton(const string& p) {
    int m = p.size();
    vector<int> pi = prefixFunction(p);
    vector<array<int, 26>> go(m + 1);
    for (int k = 0; k <= m; k++)
        for (int c = 0; c < 26; c++) {
            if (k < m && p[k] - 'a' == c) go[k][c] = k + 1;
            else go[k][c] = k == 0 ? 0 : go[pi[k - 1]][c];   // row already filled
        }
    return go;
}
