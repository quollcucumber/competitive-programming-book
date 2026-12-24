#pragma once
#include <bits/stdc++.h>
using namespace std;

struct Palindromes {
    // odd[c]:  number of odd palindromes centred at c (lengths 1, 3, ..., 2*odd[c]-1)
    // even[c]: number of even palindromes centred between c-1 and c (2, ..., 2*even[c])
    vector<int> odd, even;

    Palindromes(const string& s) : odd(s.size(), 0), even(s.size(), 0) {
        int n = s.size();
        for (int l = 0, r = -1, c = 0; c < n; c++) {       // [l, r] inclusive, both ends
            int k = c > r ? 1 : min(odd[l + r - c], r - c + 1);
            while (c - k >= 0 && c + k < n && s[c - k] == s[c + k]) k++;
            odd[c] = k;
            if (c + k - 1 > r) l = c - k + 1, r = c + k - 1;
        }
        for (int l = 0, r = -1, c = 0; c < n; c++) {
            int k = c > r ? 0 : min(even[l + r - c + 1], r - c + 1);
            while (c - k - 1 >= 0 && c + k < n && s[c - k - 1] == s[c + k]) k++;
            even[c] = k;
            if (c + k - 1 > r) l = c - k, r = c + k - 1;
        }
    }

    // Is s[l..r] a palindrome? Needs 0 <= l <= r < n.
    bool isPalindrome(int l, int r) const {
        int len = r - l + 1, c = l + len / 2;
        return len % 2 ? 2 * odd[c] - 1 >= len : 2 * even[c] >= len;
    }
};
