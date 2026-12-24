#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-automaton/sam.hpp"

// m[i] = length of the longest suffix of t[0..i] that is a substring of the automaton's
// string. O(|t|). The maximum over i is the longest common substring length.
vector<int> matchingLengths(const SuffixAutomaton& sam, const string& t) {
    vector<int> m;
    int v = 0, len = 0;
    for (char ch : t) {
        int c = ch - 'a';
        while (v && !sam.st[v].next[c]) {    // cannot append c: drop letters in front
            v = sam.st[v].link;
            len = sam.st[v].len;
        }
        if (sam.st[v].next[c]) v = sam.st[v].next[c], len++;
        m.push_back(len);
    }
    return m;
}
