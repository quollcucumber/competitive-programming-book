#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-array/suffix_array.hpp"
#include "suffix-array/lcp.hpp"

// Longest string that is a substring of both a and b. Neither may contain '\1'.
string longestCommonSubstring(const string& a, const string& b) {
    string s = a + '\1' + b;
    vector<int> sa = suffixArray(s), lcp = lcpArray(s, sa);
    int na = a.size(), best = 0, where = 0;
    for (int k = 1; k < (int)s.size(); k++) {
        bool fromA = sa[k] < na, prevFromA = sa[k - 1] < na;
        if (fromA != prevFromA && lcp[k] > best) best = lcp[k], where = sa[k];
    }
    return s.substr(where, best);
}
