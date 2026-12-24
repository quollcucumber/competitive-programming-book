#pragma once
#include <bits/stdc++.h>
using namespace std;

// lcp[k] = common prefix length of the suffixes sa[k-1] and sa[k]; lcp[0] = 0. O(n).
vector<int> lcpArray(const string& s, const vector<int>& sa) {
    int n = s.size(), h = 0;
    vector<int> pos(n), lcp(n);
    for (int k = 0; k < n; k++) pos[sa[k]] = k;
    for (int i = 0; i < n; i++) {
        if (pos[i] == 0) { h = 0; continue; }        // no suffix before it
        int j = sa[pos[i] - 1];
        while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
        lcp[pos[i]] = h;
        if (h > 0) h--;                              // the next value is at least h - 1
    }
    return lcp;
}
