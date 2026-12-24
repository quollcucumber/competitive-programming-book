#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "manacher/manacher.hpp"

// Start and length of the longest palindromic substring (leftmost). {0, 0} if s is empty.
pair<int, int> longestPalindrome(const string& s) {
    Palindromes p(s);
    pair<int, int> best = {0, 0};
    auto take = [&](int start, int len) {
        if (len > best.second || (len == best.second && start < best.first))
            best = {start, len};
    };
    for (int c = 0; c < (int)s.size(); c++) {
        take(c - p.odd[c] + 1, 2 * p.odd[c] - 1);
        take(c - p.even[c], 2 * p.even[c]);
    }
    return best;
}

// Number of pairs l <= r with s[l..r] a palindrome.
long long countPalindromes(const string& s) {
    Palindromes p(s);
    return accumulate(p.odd.begin(), p.odd.end(), 0LL)
         + accumulate(p.even.begin(), p.even.end(), 0LL);
}

// len[e] = length of the longest palindrome that ends at position e.
vector<int> longestEndingAt(const string& s) {
    int n = s.size();
    Palindromes p(s);
    vector<int> len(n);
    int co = 0, ce = 0;                 // leftmost centres that still reach e
    for (int e = 0; e < n; e++) {
        while (co + p.odd[co] - 1 < e) co++;
        while (ce < n && ce + p.even[ce] - 1 < e) ce++;
        len[e] = 2 * (e - co) + 1;
        if (ce <= e) len[e] = max(len[e], 2 * (e - ce + 1));
    }
    return len;
}
