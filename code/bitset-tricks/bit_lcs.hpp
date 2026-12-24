#pragma once
#include <bits/stdc++.h>
using namespace std;

// Length of a longest common subsequence of a and b.
int bitLcs(const string& a, const string& b) {
    using u64 = unsigned long long;
    int words = (b.size() + 63) / 64;
    vector<vector<u64>> match(256, vector<u64>(words, 0));  // match[c]: where b has c
    for (size_t j = 0; j < b.size(); j++)
        match[(unsigned char)b[j]][j >> 6] |= 1ULL << (j & 63);
    vector<u64> s(words, 0);  // bit j: does the table row grow at column j?
    for (unsigned char ch : a) {
        u64 carry = 1, borrow = 0;
        for (int k = 0; k < words; k++) {
            u64 x = s[k] | match[ch][k];
            u64 y = s[k] << 1 | carry;  // y = 2s + 1: the lowest position of each block
            carry = s[k] >> 63;
            u64 d = x - y - borrow;
            borrow = x < y || (x == y && borrow);
            s[k] = x & (x ^ d);
        }
    }
    int length = 0;
    for (u64 x : s) length += __builtin_popcountll(x);
    return length;
}
