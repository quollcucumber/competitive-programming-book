#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "string-hashing/string_hash.hpp"

// Longest common prefix of the substrings s[i, iEnd) and t[j, jEnd).
int lcp(const StringHash& s, int i, int iEnd, const StringHash& t, int j, int jEnd) {
    int good = 0, bad = min(iEnd - i, jEnd - j) + 1;   // length good works, bad does not
    while (bad - good > 1) {
        int mid = (good + bad) / 2;
        if (s.get(i, i + mid) == t.get(j, j + mid)) good = mid;
        else bad = mid;
    }
    return good;
}

// Is s[i, iEnd) before s[j, jEnd) in dictionary order? hs must be the hash of s.
bool substringLess(const string& s, const StringHash& hs,
                   int i, int iEnd, int j, int jEnd) {
    int len = lcp(hs, i, iEnd, hs, j, jEnd);
    if (j + len == jEnd) return false;         // second one ended: it is a prefix
    if (i + len == iEnd) return true;          // first one is a proper prefix
    return s[i + len] < s[j + len];
}
