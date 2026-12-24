#pragma once
#include <bits/stdc++.h>
using namespace std;

// A longest common subsequence of a and b. Time and memory O(|a| * |b|).
string longestCommon(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    // len[i][j] is for the first i letters of a and the first j letters of b
    vector<vector<int>> len(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            len[i][j] = a[i - 1] == b[j - 1] ? len[i - 1][j - 1] + 1
                                             : max(len[i - 1][j], len[i][j - 1]);
    string common;
    for (int i = n, j = m; i > 0 && j > 0;) {
        if (a[i - 1] == b[j - 1]) { common += a[i - 1]; i--; j--; }
        else if (len[i - 1][j] >= len[i][j - 1]) i--;
        else j--;
    }
    reverse(common.begin(), common.end());
    return common;
}
