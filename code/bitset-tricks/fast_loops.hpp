#pragma once
#include <bits/stdc++.h>
using namespace std;

// Ask for vector code in the two functions below only. The judge must support AVX2.
#define FAST __attribute__((target("avx2"), optimize("O3")))

// How many of a[0..n-1] are smaller than x?
FAST int countSmaller(const int* a, int n, int x) {
    int c = 0;
    for (int i = 0; i < n; i++) c += a[i] < x;  // no if, so nothing to predict
    return c;
}

// c = a * b for n x n matrices stored row by row, modulo 2^32. c must not overlap a or b.
FAST void multiply(const unsigned* a, const unsigned* b, unsigned* c, int n) {
    fill(c, c + (size_t)n * n, 0u);
    for (int i = 0; i < n; i++)
        for (int k = 0; k < n; k++) {  // k before j: the inner loop walks along rows
            unsigned x = a[(size_t)i * n + k];
            const unsigned* from = b + (size_t)k * n;
            unsigned* to = c + (size_t)i * n;
            for (int j = 0; j < n; j++) to[j] += x * from[j];
        }
}
