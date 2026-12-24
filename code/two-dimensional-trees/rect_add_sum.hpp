#pragma once
#include <bits/stdc++.h>
using namespace std;

// N x M table of zeros. Add v to a rectangle, sum over a rectangle.
struct RectAddSum {
    int N, M;
    vector<array<long long, 4>> t;        // four Fenwick trees: sums of D, iD, jD, ijD

    RectAddSum(int n, int m) : N(n), M(m), t((n + 1) * (m + 1)) {}

    void corner(int i, int j, long long v) {               // D(i, j) += v
        if (i == N || j == M) return;
        for (int x = i + 1; x <= N; x += x & -x)
            for (int y = j + 1; y <= M; y += y & -y) {
                auto& c = t[x * (M + 1) + y];
                c[0] += v; c[1] += v * i; c[2] += v * j; c[3] += v * i * j;
            }
    }
    long long prefix(int r, int c) const {                 // rows 0..r-1, columns 0..c-1
        array<long long, 4> s{};
        for (int x = r; x > 0; x -= x & -x)
            for (int y = c; y > 0; y -= y & -y)
                for (int k = 0; k < 4; k++) s[k] += t[x * (M + 1) + y][k];
        return s[0] * r * c - s[1] * c - s[2] * r + s[3];
    }
    void add(int r1, int r2, int c1, int c2, long long v) {
        corner(r1, c1, v); corner(r1, c2, -v); corner(r2, c1, -v); corner(r2, c2, v);
    }
    long long sum(int r1, int r2, int c1, int c2) const {
        return prefix(r2, c2) - prefix(r1, c2) - prefix(r2, c1) + prefix(r1, c1);
    }
};
