#pragma once
#include <bits/stdc++.h>
using namespace std;

// Number of different subsequences of s, the empty one included, modulo mod.
// The letters must be 'a'..'z'.
long long countDistinctSubsequences(const string& s, long long mod) {
    long long total = 1 % mod;              // only the empty subsequence so far
    array<long long, 26> endingWith{};      // how many of them end with each letter
    for (char ch : s) {
        int c = ch - 'a';
        long long now = total;              // put ch after every subsequence we have
        total = (2 * total - endingWith[c] + mod) % mod;  // those were counted before
        endingWith[c] = now;
    }
    return total;
}
