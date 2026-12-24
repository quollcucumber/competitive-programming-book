#pragma once
#include <bits/stdc++.h>
using namespace std;

#include "sieves/trial_division.hpp"

// n >= 1 for all three. Each costs one factorisation, O(sqrt n).
long long countDivisors(long long n) {
    long long result = 1;
    for (auto [p, e] : factorise(n)) result *= e + 1;
    return result;
}

long long sumDivisors(long long n) {  // the answer must fit in a long long
    long long result = 1;
    for (auto [p, e] : factorise(n)) {
        long long s = 1;
        for (int k = 0; k < e; k++) s = s * p + 1;  // ends as 1 + p + ... + p^e
        result *= s;
    }
    return result;
}

long long totient(long long n) {
    long long result = n;
    for (auto [p, e] : factorise(n)) result = result / p * (p - 1);
    return result;
}
