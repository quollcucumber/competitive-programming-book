#pragma once
#include <bits/stdc++.h>
using namespace std;

// Many questions about numbers x with 0 <= x < 10^18 and digit sum s, 0 <= s <= 162.
struct DigitSumQueries {
    static constexpr int DIGITS = 18, MAX_SUM = 9 * DIGITS;
    // ways[r][s] = number of strings of r digits (leading zeros allowed) with sum s
    long long ways[DIGITS + 1][MAX_SUM + 1] = {};
    long long pow10[DIGITS + 1];

    DigitSumQueries() {
        ways[0][0] = pow10[0] = 1;
        for (int r = 1; r <= DIGITS; r++) {
            pow10[r] = pow10[r - 1] * 10;
            for (int s = 0; s <= MAX_SUM; s++)
                for (int d = 0; d <= min(9, s); d++)
                    ways[r][s] += ways[r - 1][s - d];
        }
    }

    // How many x with 0 <= x < N have digit sum s? N <= 10^18.
    long long countBelow(long long N, int s) const {
        if (N == pow10[DIGITS]) return ways[DIGITS][s];
        long long res = 0;
        for (int r = DIGITS - 1; r >= 0; r--) {  // r digits come after this one
            int digit = N / pow10[r] % 10;
            for (int d = 0; d < digit && d <= s; d++) res += ways[r][s - d];
            s -= digit;
            if (s < 0) break;
        }
        return res;
    }

    // The k-th smallest x < 10^18 with digit sum s (k = 1 is the first), or -1.
    long long kth(long long k, int s) const {
        if (k > ways[DIGITS][s]) return -1;
        long long x = 0;
        for (int r = DIGITS - 1; r >= 0; r--) {
            int d = 0;
            while (ways[r][s - d] < k) k -= ways[r][s - d], d++;
            x += d * pow10[r];
            s -= d;
        }
        return x;
    }
};
