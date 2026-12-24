#pragma once
#include <bits/stdc++.h>
using namespace std;

// Length of the longest correctly nested subsequence of s, over ()[]{}.
int longestNested(const string& s) {
    int n = s.size();
    auto fits = [](char x, char y) {
        return (x == '(' && y == ')') || (x == '[' && y == ']') || (x == '{' && y == '}');
    };
    // best[l][r] is for the letters l, ..., r-1; empty intervals have value 0
    vector<vector<int>> best(n + 1, vector<int>(n + 1, 0));
    for (int l = n - 1; l >= 0; l--)
        for (int r = l + 1; r <= n; r++) {
            best[l][r] = best[l + 1][r];           // letter l is not used
            for (int k = l + 1; k < r; k++)        // letter l is closed by letter k
                if (fits(s[l], s[k]))
                    best[l][r] = max(best[l][r], best[l + 1][k] + 2 + best[k + 1][r]);
        }
    return best[0][n];
}
