#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-array/lcp_query.hpp"

struct Run { int l, r, p; };                    // s[l, r) with smallest period p

// All runs of s, each once, sorted by (l, r). O(n log n).
vector<Run> findRuns(const string& s) {
    int n = s.size();
    LcpQuery fwd(s), bwd(string(s.rbegin(), s.rend()));
    auto lcp = [&](int a, int b) { return fwd.lcp(a, b); };
    // Common suffix length of s[0, a) and s[0, b).
    auto lcs = [&](int a, int b) { return bwd.lcp(n - a, n - b); };
    vector<Run> runs;
    for (bool flip : {false, true}) {           // normal order, then reversed alphabet
        auto smaller = [&](int a, int b) {      // is suffix a < suffix b?  (a > b)
            int h = lcp(a, b);
            return a + h == n || (s[a + h] < s[b + h]) != flip;
        };
        vector<int> later = {n};                // stack of candidates for "next smaller"
        for (int i = n - 1; i >= 0; i--) {
            while (later.back() != n && !smaller(later.back(), i)) later.pop_back();
            int e = later.back(), p = e - i;    // s[i, e) = longest Lyndon word at i
            later.push_back(i);
            int l = i - lcs(i, e), r = e + lcp(i, e);
            if (r - l >= 2 * p) runs.push_back({l, r, p});
        }
    }
    auto key = [](const Run& x) { return make_tuple(x.l, x.r, x.p); };
    sort(runs.begin(), runs.end(), [&](auto& x, auto& y) { return key(x) < key(y); });
    runs.erase(unique(runs.begin(), runs.end(),
                      [&](auto& x, auto& y) { return key(x) == key(y); }), runs.end());
    return runs;
}
