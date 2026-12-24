#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;  // must be prime

long long power(long long base, long long exp) {
    long long result = 1;
    for (base %= MOD; exp > 0; exp /= 2, base = base * base % MOD)
        if (exp % 2) result = result * base % MOD;
    return result;
}

// Shortest c with a[i] = c[0] a[i-1] + c[1] a[i-2] + ... for all i >= c.size().
// O(n^2) for n terms. Exact for the infinite sequence if n >= 2 * (true order).
vector<long long> berlekampMassey(const vector<long long>& a) {
    vector<long long> cur, old;     // old = the rule just before cur last got longer
    int oldFail = -1;               // the position where old failed ...
    long long oldGap = 0;           // ... and the gap it had there
    for (int i = 0; i < (int)a.size(); i++) {
        long long gap = a[i];
        for (size_t j = 0; j < cur.size(); j++)
            gap = (gap + (MOD - cur[j]) * a[i - 1 - j]) % MOD;
        if (gap == 0) continue;
        if (oldFail == -1) {        // first non-zero term: a rule with nothing to check
            cur.assign(i + 1, 0);
            oldFail = i, oldGap = gap;
            continue;
        }
        long long scale = gap * power(oldGap, MOD - 2) % MOD;
        int shift = i - oldFail;
        vector<long long> next = cur;
        next.resize(max(cur.size(), old.size() + shift), 0);
        next[shift - 1] = (next[shift - 1] + scale) % MOD;
        for (size_t j = 0; j < old.size(); j++)
            next[shift + j] = (next[shift + j] + (MOD - scale) * old[j]) % MOD;
        if (next.size() > cur.size()) old = cur, oldFail = i, oldGap = gap;
        cur = next;
    }
    return cur;
}
