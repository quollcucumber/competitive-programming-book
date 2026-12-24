#pragma once
#include <bits/stdc++.h>
using namespace std;

// pi[i] = length of the longest proper border of s[0..i].
vector<int> prefixFunction(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int k = pi[i - 1];                             // longest candidate first
        while (k > 0 && s[k] != s[i]) k = pi[k - 1];   // next shorter border
        if (s[k] == s[i]) k++;
        pi[i] = k;
    }
    return pi;
}
