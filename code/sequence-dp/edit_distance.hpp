#pragma once
#include <bits/stdc++.h>
using namespace std;

// Fewest single-letter insertions, deletions and replacements that turn a into b.
int editDistance(const string& a, const string& b) {
    int n = a.size(), m = b.size();
    vector<int> row(m + 1);
    iota(row.begin(), row.end(), 0);  // empty prefix of a: insert j letters
    for (int i = 1; i <= n; i++) {
        int diagonal = row[0];        // the value for (i-1, j-1)
        row[0] = i;                   // empty prefix of b: delete i letters
        for (int j = 1; j <= m; j++) {
            int above = row[j];       // the value for (i-1, j)
            row[j] = min({above + 1, row[j - 1] + 1,
                          diagonal + (a[i - 1] != b[j - 1])});
            diagonal = above;
        }
    }
    return row[m];
}
