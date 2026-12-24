#pragma once
#include <bits/stdc++.h>
using namespace std;

// Table of N x M numbers (N, M >= 1). Set one cell, maximum over a rectangle.
struct RectMax {
    static constexpr long long NONE = LLONG_MIN;
    int N, M;
    vector<vector<long long>> t;          // t[i] is the inner tree of outer node i

    RectMax(int n, int m) : N(n), M(m), t(2 * n, vector<long long>(2 * m, NONE)) {}

    void set(int r, int c, long long v) {
        for (int i = r + N; i >= 1; i /= 2) {
            auto& in = t[i];
            in[c + M] = i >= N ? v : max(t[2 * i][c + M], t[2 * i + 1][c + M]);
            for (int j = (c + M) / 2; j >= 1; j /= 2) in[j] = max(in[2 * j], in[2 * j + 1]);
        }
    }
    long long inner(const vector<long long>& in, int c1, int c2) const {
        long long best = NONE;
        for (c1 += M, c2 += M; c1 < c2; c1 /= 2, c2 /= 2) {
            if (c1 & 1) best = max(best, in[c1++]);
            if (c2 & 1) best = max(best, in[--c2]);
        }
        return best;
    }
    // rows r1..r2-1 and columns c1..c2-1; NONE if the rectangle is empty
    long long query(int r1, int r2, int c1, int c2) const {
        long long best = NONE;
        for (r1 += N, r2 += N; r1 < r2; r1 /= 2, r2 /= 2) {
            if (r1 & 1) best = max(best, inner(t[r1++], c1, c2));
            if (r2 & 1) best = max(best, inner(t[--r2], c1, c2));
        }
        return best;
    }
};
