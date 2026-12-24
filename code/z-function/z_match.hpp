#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "z-function/z_function.hpp"

// lead[i] = how many characters of pattern match text starting at text position i.
vector<int> matchLengths(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    vector<int> z = zFunction(pattern + text), lead(n);
    for (int i = 0; i < n; i++) lead[i] = min(z[m + i], m);   // cut at the seam
    return lead;
}

// Starts i where text[i..i+m-1] differs from pattern in at most one place.
vector<int> findWithOneMistake(string text, string pattern) {
    int n = text.size(), m = pattern.size();
    vector<int> lead = matchLengths(text, pattern), found;
    reverse(text.begin(), text.end());
    reverse(pattern.begin(), pattern.end());
    vector<int> tail = matchLengths(text, pattern);
    for (int i = 0; i + m <= n; i++)
        if (lead[i] + tail[n - i - m] >= m - 1) found.push_back(i);
    return found;
}
