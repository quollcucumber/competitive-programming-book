#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "prefix-function/prefix_function.hpp"

// All positions where pattern starts in text (0-based). pattern is not empty.
vector<int> kmpFind(const string& text, const string& pattern) {
    vector<int> pi = prefixFunction(pattern), found;
    int m = pattern.size(), k = 0;     // k = how many pattern characters are matched
    for (int i = 0; i < (int)text.size(); i++) {
        if (k == m) k = pi[k - 1];     // after a full match, fall back first
        while (k > 0 && pattern[k] != text[i]) k = pi[k - 1];
        if (pattern[k] == text[i]) k++;
        if (k == m) found.push_back(i - m + 1);
    }
    return found;
}
