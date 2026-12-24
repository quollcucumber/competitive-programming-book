#pragma once
#include <bits/stdc++.h>
using namespace std;

// Sum of all x with 0 <= x <= N and digit sum s, modulo MOD.
// N is a decimal string without leading zeros (or "0"), so it may be very long.
struct DigitSumTotal {
    static constexpr long long MOD = 998244353;
    struct Res { long long cnt, sum; };  // number of endings, sum of their values
    string num;
    vector<long long> pow10;
    vector<vector<Res>> memo;            // only for tight = false

    Res f(int i, int left, bool tight) {
        if (left < 0) return {0, 0};
        if (i == (int)num.size()) return {left == 0, 0};
        if (!tight && memo[i][left].cnt != -1) return memo[i][left];
        int top = tight ? num[i] - '0' : 9;
        long long place = pow10[num.size() - 1 - i];
        Res res = {0, 0};
        for (int d = 0; d <= top; d++) {
            Res sub = f(i + 1, left - d, tight && d == top);
            res.cnt = (res.cnt + sub.cnt) % MOD;
            res.sum = (res.sum + d * place % MOD * sub.cnt + sub.sum) % MOD;
        }
        if (!tight) memo[i][left] = res;
        return res;
    }

    long long total(const string& N, int s) {
        num = N;
        pow10.assign(num.size(), 1);
        for (size_t p = 1; p < num.size(); p++) pow10[p] = pow10[p - 1] * 10 % MOD;
        memo.assign(num.size(), vector<Res>(s + 1, {-1, 0}));
        return f(0, s, true).sum;
    }
};
