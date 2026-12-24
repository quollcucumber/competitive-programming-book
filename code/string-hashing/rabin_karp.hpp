#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "string-hashing/string_hash.hpp"

// All positions where pattern starts in text (0-based). pattern is not empty.
vector<int> findByHash(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    StringHash ht(text), hp(pattern);
    vector<int> found;
    for (int i = 0; i + m <= n; i++)
        if (ht.get(i, i + m) == hp.get(0, m)) found.push_back(i);
    return found;
}
