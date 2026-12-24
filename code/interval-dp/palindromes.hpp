#pragma once
#include <bits/stdc++.h>
using namespace std;

// A longest palindromic subsequence of s.
string longestPalSubsequence(const string& s) {
    int n = s.size();
    vector<vector<int>> len(n + 1, vector<int>(n + 1, 0));  // letters l, ..., r-1
    for (int l = n - 1; l >= 0; l--) {
        len[l][l + 1] = 1;
        for (int r = l + 2; r <= n; r++)
            len[l][r] = s[l] == s[r - 1] ? len[l + 1][r - 1] + 2
                                         : max(len[l + 1][r], len[l][r - 1]);
    }
    string left, middle;
    for (int l = 0, r = n; l < r;) {
        if (r - l == 1) { middle = s[l]; break; }
        if (s[l] == s[r - 1]) { left += s[l]; l++; r--; }
        else if (len[l + 1][r] >= len[l][r - 1]) l++;
        else r--;
    }
    return left + middle + string(left.rbegin(), left.rend());
}

// Fewest contiguous palindromic pieces that s can be cut into (0 for the empty string).
int fewestPalPieces(const string& s) {
    int n = s.size();
    vector<vector<char>> pal(n + 1, vector<char>(n + 1, true));  // lengths 0, 1: true
    for (int l = n - 1; l >= 0; l--)
        for (int r = l + 2; r <= n; r++)
            pal[l][r] = s[l] == s[r - 1] && pal[l + 1][r - 1];
    vector<int> pieces(n + 1, 0);  // pieces[r] is for the first r letters
    for (int r = 1; r <= n; r++) {
        pieces[r] = r;
        for (int l = 0; l < r; l++)  // the last piece is l, ..., r-1
            if (pal[l][r]) pieces[r] = min(pieces[r], pieces[l] + 1);
    }
    return pieces[n];
}
