#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "inverse.hpp"

// k balls go into n boxes independently and uniformly. X = number of empty boxes.
// Returns {E[X], E[X^2]} modulo a prime mod > n. Needs n >= 1.
pair<long long, long long> emptyBoxes(long long n, long long k, long long mod) {
    long long inv = inverse(n, mod);
    long long one = power((n - 1) * inv, k, mod);           // P(a fixed box is empty)
    long long two = n < 2 ? 0 : power((n - 2) * inv, k, mod);   // P(two fixed boxes are)
    long long mean = n % mod * one % mod;
    long long square = (mean + n * (n - 1) % mod * two) % mod;
    return {mean, square};
}
