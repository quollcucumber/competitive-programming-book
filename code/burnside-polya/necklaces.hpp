#pragma once
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long power(long long base, long long exp) {
    long long result = 1;
    for (base %= MOD; exp > 0; exp /= 2, base = base * base % MOD)
        if (exp % 2) result = result * base % MOD;
    return result;
}

long long totient(long long n) {
    long long result = n;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        while (n % p == 0) n /= p;
        result -= result / p;
    }
    if (n > 1) result -= result / n;
    return result;
}

// Sum over all n rotations of the number of colourings each one fixes.
long long rotationSum(long long n, long long colours) {
    long long sum = 0;
    for (long long d = 1; d * d <= n; d++) {
        if (n % d) continue;
        sum += totient(n / d) % MOD * power(colours, d) % MOD;
        if (d * d != n) sum += totient(d) % MOD * power(colours, n / d) % MOD;
    }
    return sum % MOD;
}

// n beads on a circle, 1 <= n < MOD. Rotations give equal necklaces.
long long necklaces(long long n, long long colours) {
    return rotationSum(n, colours) * power(n, MOD - 2) % MOD;
}

// Rotations and reflections give equal bracelets.
long long bracelets(long long n, long long colours) {
    long long sum = rotationSum(n, colours);
    if (n % 2) {
        sum += n % MOD * power(colours, (n + 1) / 2) % MOD;
    } else {
        long long half = n / 2 % MOD;
        sum += half * power(colours, n / 2) % MOD;      // axis between beads
        sum += half * power(colours, n / 2 + 1) % MOD;  // axis through two beads
    }
    return sum % MOD * power(2 * n, MOD - 2) % MOD;
}
