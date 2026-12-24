#pragma once
#include <bits/stdc++.h>
using namespace std;

// All primes <= n in increasing order.
vector<int> primesUpTo(int n) {
    vector<char> composite(max(n + 1, 0), 0);
    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (composite[i]) continue;
        primes.push_back(i);
        for (long long j = (long long)i * i; j <= n; j += i) composite[j] = 1;
    }
    return primes;
}
