#pragma once
#include <bits/stdc++.h>
using namespace std;

// Each function returns how many times its innermost line runs. All need n >= 1.
long long triangleLoop(long long n) {
    long long steps = 0;
    for (long long i = 0; i < n; i++)
        for (long long j = i + 1; j < n; j++) steps++;
    return steps;  // exactly n(n-1)/2
}

long long halvingLoop(long long n) {
    long long steps = 0;
    for (long long x = n; x > 1; x /= 2) steps++;
    return steps;  // exactly floor(log2(n))
}

long long squareRootLoop(long long n) {
    long long steps = 0;
    for (long long d = 1; d * d <= n; d++) steps++;
    return steps;  // exactly floor(sqrt(n))
}

long long multiplesLoop(long long n) {
    long long steps = 0;
    for (long long d = 1; d <= n; d++)
        for (long long m = d; m <= n; m += d) steps++;
    return steps;  // at most n(log2(n) + 1)
}
