#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "suffix-array/suffix_array.hpp"
#include "suffix-array/lcp.hpp"

// O(n log n) to build, then O(1) per query. Positions are 0-based.
struct LcpQuery {
    int n;
    vector<int> sa, pos;
    vector<vector<int>> best;   // best[j][k] = min of lcp[k .. k + 2^j - 1]

    LcpQuery(const string& s) : n(s.size()), sa(suffixArray(s)), pos(n) {
        for (int k = 0; k < n; k++) pos[sa[k]] = k;
        best.push_back(lcpArray(s, sa));
        for (int j = 1; (1 << j) <= n; j++) {
            best.push_back(vector<int>(n - (1 << j) + 1));
            for (int k = 0; k + (1 << j) <= n; k++)
                best[j][k] = min(best[j - 1][k], best[j - 1][k + (1 << (j - 1))]);
        }
    }
    // Common prefix length of the suffixes starting at a and b (n = empty suffix).
    int lcp(int a, int b) const {
        if (a == n || b == n) return 0;
        if (a == b) return n - a;
        int l = pos[a], r = pos[b];
        if (l > r) swap(l, r);
        l++;                                    // minimum of lcp[l .. r]
        int j = __lg(r - l + 1);
        return min(best[j][l], best[j][r - (1 << j) + 1]);
    }
    // Sign of comparing s[a, a+la) with s[b, b+lb): negative, zero or positive.
    int compare(int a, int la, int b, int lb) const {
        if (lcp(a, b) >= min(la, lb)) return la - lb;   // one is a prefix of the other
        return pos[a] - pos[b];
    }
};
