#pragma once
#include <bits/stdc++.h>
using namespace std;

// Lyndon factorisation in O(n). Returns the end (exclusive) of every factor.
vector<int> lyndonFactors(const string& s) {
    int n = s.size(), i = 0;
    vector<int> ends;
    while (i < n) {
        int j = i + 1, k = i;              // s[i, j) has period j - k, a Lyndon word
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j]) k = i;        // the whole of s[i, j] is one Lyndon word
            else k++;                      // the period goes on
            j++;
        }
        while (i <= k) {                   // cut off the complete copies
            i += j - k;
            ends.push_back(i);
        }
    }
    return ends;
}
