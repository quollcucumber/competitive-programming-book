#pragma once
#include <bits/stdc++.h>
using namespace std;

// z[i] = length of the longest common prefix of s and s[i..n-1]. z[0] = n.
vector<int> zFunction(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    if (n > 0) z[0] = n;
    int l = 0, r = 0;                          // box [l, r): s[l..r-1] = s[0..r-l-1]
    for (int i = 1; i < n; i++) {
        if (i < r) z[i] = min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
